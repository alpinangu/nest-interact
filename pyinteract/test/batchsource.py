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

"""Sender of the batch insert test: one insertEvents call per tick."""

import sys

import numpy as np

import interact
from batchevents import local_range, tick_events

setup = interact.Setup()
stoptime = setup.config("stoptime")
timestep = setup.config("timestep")
buf = setup.config("buffer")
per_tick = setup.config("events_per_tick")

comm = setup.comm
rank = comm.Get_rank()
size = comm.Get_size()

out = setup.publishEventOutput("out")
width = out.width()
first, local = local_range(width, rank, size)
out.map(interact.Index.GLOBAL, base=first, size=local, maxBuffered=buf)

# Argument checks, before the runtime starts.
try:
    out.insertEvents(np.zeros(2), np.zeros(1, dtype=np.int32), interact.Index.GLOBAL)
except ValueError:
    pass
else:
    # Write before exiting: an exception would be lost when MPI aborts.
    sys.stderr.write("batchsource: FAIL, insertEvents accepted arrays of different length\n")
    sys.stderr.flush()
    sys.exit(1)
out.insertEvents(np.empty(0), np.empty(0, dtype=np.int32), interact.Index.GLOBAL)

runtime = interact.Runtime(setup, timestep)
sent = 0
step = 0
while runtime.time() < stoptime:
    times, ids = tick_events(step, timestep, width, per_tick)
    mine = (ids >= first) & (ids < first + local)
    times = np.ascontiguousarray(times[mine])
    ids = np.ascontiguousarray(ids[mine])
    out.insertEvents(times, ids, interact.Index.GLOBAL)
    sent += len(ids)
    step += 1
    runtime.tick()

sys.stderr.write(f"batchsource rank {rank}: sent {sent} events in {step} ticks\n")
runtime.finalize()
