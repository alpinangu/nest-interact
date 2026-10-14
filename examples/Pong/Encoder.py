#!/usr/bin/env python3
import interact as mn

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

h = mn.EncoderHandler(encoder)
#print(h.echo([3.0]))
mn.encode(h)