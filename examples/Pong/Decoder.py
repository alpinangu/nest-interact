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

N_OUTPUT_CHANNELS = 20

def dec(spikes):
    counts = [0] * N_OUTPUT_CHANNELS

    for spike_id, spike_time in spikes:
        spike_id = int(spike_id)

        if 0 <= spike_id < N_OUTPUT_CHANNELS:
            counts[spike_id] += 1

    return float(max(range(N_OUTPUT_CHANNELS), key=lambda i: counts[i]))

h = interact.DecoderHandler(dec)
interact.decode(h)