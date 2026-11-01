#!/usr/bin/env python3

#  This file is part of NEST Interact.
#  Copyright (C) 2026 The NEST Initiative
#
#  This file is derived from MUSIC (https://github.com/INCF/MUSIC).
#  Modified by The NEST Initiative in 2026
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

import interact as mn
from itertools import groupby, takewhile
import sys

setup = mn.Setup()
stoptime = setup.config("stoptime")
timestep = setup.config("timestep")
buf = setup.config("buffer")
events = setup.config("events")

comm = setup.comm
rank = comm.Get_rank()
size = comm.Get_size()

out = setup.publishEventOutput("out")

width = out.width()
local = width // size
rest = width % size
firstId = rank * local

# distribute the rest:
firstId += min(rank, rest)
if rank < rest: local += 1

out.map(mn.Index.GLOBAL,
        base=firstId,
        size=local,
        maxBuffered=buf)

eventgen = ((firstId + i % local, i * stoptime / events)
            for i in range(events)) # index, time
steps = groupby(eventgen, lambda i_t: int(i_t[1]/timestep))
def step(): return next(steps, (None, None))

runtime = setup.runtime(timestep)
times = takewhile(lambda t: t < stoptime, runtime)
nextStep, nextEvents = step()
for t in times:
    if int(t/timestep) != nextStep: continue

    for index, when in nextEvents:
        sys.stderr.write("Insert rank {}: Event ({}, {}) at {}\n".
                         format(rank, index, when, t))
        out.insertEvent(when, index, mn.Index.GLOBAL)

    nextStep, nextEvents = step()

runtime.finalize()