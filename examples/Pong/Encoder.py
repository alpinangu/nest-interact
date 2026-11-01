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

import interact

N_CHANNELS = 20
N_INPUT_SPIKES = 10

# in milliseconds
INPUT_T_OFFSET_MS = 1      # 0.001 s
ISI_MS = 10                # 0.01 s

def encoder(obs):
    ball_height = int(obs[0])

    trains = [[] for _ in range(N_CHANNELS)]
    trains[ball_height] = [(INPUT_T_OFFSET_MS + i * ISI_MS) / 1000.0 for i in range(N_INPUT_SPIKES)]

    return trains

h = interact.EncoderHandler(encoder)
#print(h.echo([3.0]))
interact.encode(h)