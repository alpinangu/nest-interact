#!/usr/bin/env python3

#  This file is part of NEST Interact.
#  Copyright (C) 2026 The NEST Initiative
#
#  NEST Interact is free software: you can redistribute it and/or modify it under
#  the terms of the GNU General Public License as published by the Free
#  Software Foundation, either version 3 of the License, or (at your option)
#  any later version.
#
#  NEST Interact is distributed in the hope that it will be useful, but WITHOUT ANY
#  WARRANTY; without even the implied warranty of MERCHANTABILITY or FITNESS
#  FOR A PARTICULAR PURPOSE. See the GNU General Public License for more details.
#
#  You should have received a copy of the GNU General Public License along
#  with NEST Interact. If not, see <https://www.gnu.org/licenses/>.

"""
Event camera sender: streams the polarity events of an event camera
(through neuromorphic_drivers) or of a synthetic camera into the event
output port "out".

Channel of an event at pixel (x, y) with polarity p (0 = ON, 1 = OFF):
    p * W * H + y * W + x
where W, H are the sensor size divided by the binning factor (rounded up),
so the port width must be 2 * W * H. Event times are seconds since the
first camera packet.

The application ticks only once the camera clock has passed the end of the
current tick, so every event of a tick is inserted before the tick ends.

Configuration variables (see config.yaml):
    source            "synthetic" (default) or "camera"
    binning           pixel binning factor b >= 1 (default 1)
    timestep          tick size in seconds
    stoptime          run time in seconds
    buffer            maxBuffered of the port in ticks (default 1)
    iterator_timeout  camera: seconds to wait for a packet (default 0.01)
    synthetic_width, synthetic_height, synthetic_rate (events/s),
    synthetic_packet  (packet duration in s), synthetic_realtime (true/false)
"""

import sys
import time

import numpy as np

import interact

EVENT_DTYPE = np.dtype([("t", "<u8"), ("x", "<u2"), ("y", "<u2"), ("on", "?")])


def config(setup, name, default):
    try:
        value = setup.config(name)
    except interact.UndefinedConfig:
        return default
    # Setup.config returns non-numeric values as bytes.
    return value.decode() if isinstance(value, bytes) else value


def fail(message):
    # Write before exiting: an exception would be lost when MPI aborts.
    sys.stderr.write(f"camera_app.py: {message}\n")
    sys.stderr.flush()
    sys.exit(1)


def as_bool(value):
    return str(value).strip().lower() in ("1", "true", "yes", "on")


class SyntheticCamera:
    """Uniform random polarity events at a fixed rate; no hardware needed."""

    def __init__(self, width, height, rate, packet, realtime, seed=0):
        self.width = width
        self.height = height
        self.rate = rate
        self.packet_us = max(1, int(round(packet * 1e6)))
        self.realtime = realtime
        self.rng = np.random.default_rng(seed)

    def __iter__(self):
        """Yield (camera clock in us, events with t <= clock) per packet."""
        now_us = 0
        wall_start = time.monotonic()
        while True:
            n = self.rng.poisson(self.rate * self.packet_us * 1e-6)
            events = np.empty(n, dtype=EVENT_DTYPE)
            events["t"] = np.sort(self.rng.integers(now_us, now_us + self.packet_us, n))
            events["x"] = self.rng.integers(0, self.width, n)
            events["y"] = self.rng.integers(0, self.height, n)
            events["on"] = self.rng.random(n) < 0.5
            now_us += self.packet_us
            if self.realtime:
                delay = wall_start + now_us * 1e-6 - time.monotonic()
                if delay > 0:
                    time.sleep(delay)
            yield now_us, events


class DriverCamera:
    """First camera found by neuromorphic_drivers (0.19 API)."""

    def __init__(self, iterator_timeout):
        import neuromorphic_drivers as nd

        self.device = nd.open(iterator_timeout=iterator_timeout)
        properties = self.device.properties()
        self.width = properties.width
        self.height = properties.height
        self.last_us = 0

    def __iter__(self):
        """
        Yield (camera clock in us, polarity events or None). The clock is
        status.ring.current_t, which advances with the camera's timestamps
        even when a packet has no polarity events. On an iterator timeout
        (no data, status.ring is None) or without current_t the clock is
        the last event time.
        """
        with self.device:
            for status, packet in self.device:
                events = None if packet is None else packet.polarity_events
                ring = status.ring
                now_us = None if ring is None else getattr(ring, "current_t", None)
                if events is not None and len(events) > 0:
                    self.last_us = max(self.last_us, int(events["t"][-1]))
                if now_us is None:
                    now_us = self.last_us
                yield int(now_us), events


def main():
    setup = interact.Setup()
    timestep = float(setup.config("timestep"))
    stoptime = float(setup.config("stoptime"))
    buf = int(config(setup, "buffer", 1))
    binning = int(config(setup, "binning", 1))
    source = str(config(setup, "source", "synthetic"))

    if setup.comm.Get_size() != 1:
        fail("runs on exactly one MPI rank (np: 1)")
    if binning < 1:
        fail("binning must be >= 1")

    if source == "camera":
        camera = DriverCamera(float(config(setup, "iterator_timeout", 0.01)))
    elif source == "synthetic":
        camera = SyntheticCamera(
            int(config(setup, "synthetic_width", 128)),
            int(config(setup, "synthetic_height", 96)),
            float(config(setup, "synthetic_rate", 1e6)),
            float(config(setup, "synthetic_packet", 0.001)),
            as_bool(config(setup, "synthetic_realtime", False)),
        )
    else:
        fail(f"unknown source '{source}' (use 'camera' or 'synthetic')")

    W = -(-camera.width // binning)
    H = -(-camera.height // binning)
    plane = W * H

    out = setup.publishEventOutput("out")
    if out.width() != 2 * plane:
        fail(
            f"port width {out.width()} does not match the camera: a "
            f"{camera.width}x{camera.height} sensor with binning {binning} "
            f"needs width 2*{W}*{H} = {2 * plane}"
        )
    out.map(interact.Index.GLOBAL, base=0, size=2 * plane, maxBuffered=buf)

    runtime = interact.Runtime(setup, timestep)
    step = 0  # index of the current tick [step * timestep, (step + 1) * timestep)
    nsteps = int(np.ceil(stoptime / timestep - 1e-9))
    t0_us = None
    pending_t = np.empty(0)
    pending_id = np.empty(0, dtype=np.int32)
    sent = 0
    wall_start = time.monotonic()

    for now_us, events in camera:
        if events is not None and len(events) > 0:
            if t0_us is None:
                t0_us = int(events["t"][0])
            keep = events["t"] >= t0_us
            events = events[keep]
            times = (events["t"] - t0_us).astype(np.float64) * 1e-6
            x = events["x"].astype(np.int32) // binning
            y = events["y"].astype(np.int32) // binning
            ids = np.where(events["on"], 0, plane).astype(np.int32) + y * W + x
            pending_t = np.concatenate((pending_t, times))
            pending_id = np.concatenate((pending_id, ids))
        if t0_us is None:
            t0_us = now_us
        clock = (now_us - t0_us) * 1e-6

        # Finish every tick that the camera clock has passed.
        while step < nsteps and clock >= (step + 1) * timestep:
            k = int(np.searchsorted(pending_t, (step + 1) * timestep, side="left"))
            if k > 0:
                out.insertEvents(pending_t[:k], pending_id[:k], interact.Index.GLOBAL)
                sent += k
                pending_t = pending_t[k:]
                pending_id = pending_id[k:]
            runtime.tick()
            step += 1
        if step >= nsteps:
            break

    wall = time.monotonic() - wall_start
    sys.stderr.write(
        f"camera_app: sent {sent} events in {step} ticks "
        f"({step * timestep:g} s camera time, {wall:.2f} s wall time, "
        f"{sent / max(wall, 1e-9) / 1e6:.2f} Mevents/s)\n"
    )
    runtime.finalize()


if __name__ == "__main__":
    main()
