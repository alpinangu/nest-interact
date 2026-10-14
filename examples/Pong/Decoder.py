#!/usr/bin/env python3
import interact as mn

N_OUTPUT_CHANNELS = 20

def dec(spikes):
    counts = [0] * N_OUTPUT_CHANNELS

    for spike_id, spike_time in spikes:
        spike_id = int(spike_id)

        if 0 <= spike_id < N_OUTPUT_CHANNELS:
            counts[spike_id] += 1

    return float(max(range(N_OUTPUT_CHANNELS), key=lambda i: counts[i]))

h = mn.DecoderHandler(dec)
mn.decode(h)