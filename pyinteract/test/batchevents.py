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
Shared helpers for the batch insert test (batchsource.py, batchlogger.py).

The events of each tick depend only on the tick number and the port width,
so sender and receiver can regenerate them independently of how many MPI
ranks each side has.
"""

import numpy as np


def local_range(width, rank, size):
    """Contiguous block of global indices owned by rank (as in eventsource.py)."""
    local = width // size
    rest = width % size
    first = rank * local + min(rank, rest)
    if rank < rest:
        local += 1
    return first, local


def tick_events(step, timestep, width, per_tick):
    """
    Events of tick step, sorted by time: float64 times in
    [step * timestep, (step + 1) * timestep) and int32 global indices.
    Includes repeated indices and identical times.
    """
    rng = np.random.default_rng(1000 + step)
    n = int(rng.integers(0, 2 * per_tick + 1))
    t0 = step * timestep
    times = t0 + rng.random(n) * timestep
    # A few events share a time, as camera events with equal timestamps do.
    times[: n // 10] = t0 + 0.5 * timestep
    # Guard against round-off pushing a time into the next tick.
    times = np.minimum(times, np.nextafter(t0 + timestep, t0))
    ids = rng.integers(0, width, n).astype(np.int32)
    order = np.argsort(times, kind="stable")
    return times[order], ids[order]


def expected_events(steps, timestep, width, per_tick, first, local):
    """All (index, time) pairs with index in [first, first + local)."""
    expected = []
    for step in range(steps):
        times, ids = tick_events(step, timestep, width, per_tick)
        mine = (ids >= first) & (ids < first + local)
        expected.extend(zip(ids[mine].tolist(), times[mine].tolist()))
    return sorted(expected)
