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
Stand-in receiver for camera_app.py (replace it with NEST): counts the
events it receives per polarity and checks that each arrives no earlier
than the tick it belongs to.
"""

import sys

import interact

setup = interact.Setup()
timestep = float(setup.config("timestep"))
stoptime = float(setup.config("stoptime"))
buf = int(setup.config("buffer"))

comm = setup.comm
rank = comm.Get_rank()
size = comm.Get_size()

inp = setup.publishEventInput("in")
width = inp.width()
local = width // size
rest = width % size
first = rank * local + min(rank, rest)
if rank < rest:
    local += 1

counts = [0, 0]  # ON, OFF
late = 0
now = 0.0


def on_event(t, index_type, index):
    global late
    counts[index >= width // 2] += 1
    if t < now - timestep:
        late += 1


inp.map(on_event, interact.Index.GLOBAL, base=first, size=local, maxBuffered=buf)

runtime = interact.Runtime(setup, timestep)
while runtime.time() <= stoptime:
    now = runtime.time()
    runtime.tick()
runtime.finalize()

sys.stderr.write(
    f"receiver rank {rank}: {counts[0]} ON and {counts[1]} OFF events, "
    f"{late} late\n"
)
