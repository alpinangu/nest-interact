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
Receiver of the batch insert test: checks that every event sent by
batchsource.py arrives exactly once, with its exact time and index.
Exits with status 1 on any mismatch.
"""

import math
import sys

import interact
from batchevents import expected_events, local_range

setup = interact.Setup()
stoptime = setup.config("stoptime")
timestep = setup.config("timestep")
buf = setup.config("buffer")
per_tick = setup.config("events_per_tick")

comm = setup.comm
rank = comm.Get_rank()
size = comm.Get_size()

inp = setup.publishEventInput("in")
width = inp.width()
first, local = local_range(width, rank, size)

received = []


def eventfunc(d, t, i):
    received.append((i, d))


inp.map(eventfunc, interact.Index.GLOBAL, base=first, size=local, maxBuffered=buf)

runtime = interact.Runtime(setup, timestep)
while runtime.time() <= stoptime:
    runtime.tick()
runtime.finalize()

# The sender inserts events for every tick that starts before stoptime.
steps = math.ceil(stoptime / timestep - 1e-9)
expected = expected_events(steps, timestep, width, per_tick, first, local)
received.sort()

if received != expected:
    missing = sorted(set(expected) - set(received))[:5]
    extra = sorted(set(received) - set(expected))[:5]
    sys.stderr.write(
        f"batchlogger rank {rank}: FAIL, received {len(received)} events, "
        f"expected {len(expected)}; missing e.g. {missing}; unexpected e.g. {extra}\n"
    )
    sys.exit(1)

sys.stderr.write(f"batchlogger rank {rank}: OK, received all {len(received)} events\n")
