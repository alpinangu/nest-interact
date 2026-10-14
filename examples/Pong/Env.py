#!/usr/bin/env python3

# -*- coding: utf-8 -*-
#
# run_simulations.py
#
# This file is part of NEST.
#
# Copyright (C) 2004 The NEST Initiative
#
# NEST is free software: you can redistribute it and/or modify
# it under the terms of the GNU General Public License as published by
# the Free Software Foundation, either version 2 of the License, or
# (at your option) any later version.
#
# NEST is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
# GNU General Public License for more details.
#
# You should have received a copy of the GNU General Public License
# along with NEST.  If not, see <http://www.gnu.org/licenses/>.

r"""Application to train networks to play pong against each other
----------------------------------------------------------------
This program makes two spiking neural networks of two layers each compete
against each other in encoding an input-output mapping within their weights.

The script is centered around a simulation of the classic game Pong
in which the vertical position of the ball determines the input for both
'players' and their output activation after a predetermined simulation
time changes the paddle positions within the game.

The output of the script stores information about the state of the game,
and both networks after every simulation step. this data is saved to three
.pkl files after the simulation is complete, which can be used to visualize
the output (e.g., using :doc:`generate_gif.py <generate_gif>`).

The idea for this simulation as well as the core of the R-STDP and Pong
implementation are from [1]_ and were created by Timo Wunderlich and Electronic
Vision(s) (The original implementation can be found
`here <https://github.com/electronicvisions/model-sw-pong>`_).
The visualization and implementation of dopaminergic learning, as well as
changes to the existing codebase were developed by Johannes Gille (2022).

See Also
---------
:doc:`Code for visualizing the output <generate_gif>`


References
----------
.. [1] Wunderlich T., et al (2019). Demonstrating advantages of
       neuromorphic computation: a pilot study. Frontiers in neuroscience, 13,
       260. https://doi.org/10.3389/fnins.2019.00260

:Authors: J Gille, T Wunderlich, Electronic Vision(s)
"""

import argparse
import datetime
import gzip
import logging
import os
import pickle
import sys
import time

#import nest
import interact as mn
from itertools import takewhile

import numpy as np

import gymnasium as gym
from gymnasium.wrappers import RecordVideo
import ale_py

POLL_TIME = 200

class AIPong:
    def __init__(self, out_dir=""):
        """A class to run and store pong simulations of two competing spiking
        neural networks.

        Args:
            p1 (PongNet): Network to play on the left side.
            out_folder (str, optional): Name of the output folder. Defaults to
            current time stamp (YYYY-mm-dd-HH-MM-SS).
        """
        gym.register_envs(ale_py)
        self.env = gym.make("PongNoFrameskip-v4", render_mode="rgb_array", mode=0, difficulty=0)
        

        self.env = RecordVideo(
            self.env,
            video_folder="videos",
            name_prefix="custom-decoder",
            episode_trigger=lambda episode_id: True,  # record every episode
        )

        if out_dir == "":
            out_dir = "{0:%Y-%m-%d}".format(datetime.datetime.now())
        if os.path.exists(out_dir):
            print(f"output folder {out_dir} already exists!")
            sys.exit()
        os.mkdir(out_dir)
        self.out_dir = out_dir

    def find_ball_at_y(self, obs):
        frame = obs[34:194]
        gray = frame.mean(axis=2)
        ys, xs = np.where(gray > 200)

        if len(ys) == 0:
            return 8
        return int(ys.mean() // 8)
    
    def find_paddle_at_y(self, obs):
        frame = obs[34:194, 140:143]
        gray = frame.mean(axis=2)
        ys, xs = np.where((gray > 120) & (gray < 200))

        if len(ys) == 0:
            return 8
        
        return int(ys.mean() // 8)

    def run_games(self, max_runs=10000):
        """Runs a simulation of pong games and stores the results.

        Args:
            max_runs (int, optional): Number of iterations to simulate.
            Defaults to 10000.
        """

        start_time = time.time()
        self.run = 0
        obs, _ = self.env.reset()

        logging.info(f"Starting simulation of {max_runs} iterations of " f"{POLL_TIME}ms each.")

        times = takewhile(lambda t: t < max_runs*POLL_TIME*timestep, runtime)
        for tick_idx, music_time in enumerate(times):
            self.input_index = self.find_ball_at_y(obs)
            out[0] = self.input_index
            if tick_idx % POLL_TIME == 0:

                if self.run % 100 == 0:
                    logging.info(f"{round(time.time() - start_time, 2)}: Run " f"{self.run}")

                position_diff = readout[0] - self.find_paddle_at_y(obs)
                if position_diff > 0:
                    action = 3
                elif position_diff == 0:
                    action = 0
                else:
                    action = 2

                obs, reward, terminated, truncated, info = self.env.step(action)
                if terminated or truncated:
                    obs, info = self.env.reset()

                self.run += 1

        end_time = time.time()
        logging.info(
            f"Simulation of {max_runs} runs complete after: " f"{datetime.timedelta(seconds=end_time - start_time)}"
        )

        logging.info("Env is Done.")
        runtime.finalize()
        self.env.close()

parser = argparse.ArgumentParser()
parser.add_argument("--runs", type=int, default=600, help="Number of game steps to simulate.")
parser.add_argument("--debug", action="store_true", help="Verbose debugging output.")
parser.add_argument(
    "--out_dir",
    type=str,
    default="",
    help="Directory to save experiments to. Defaults to \
                    current time stamp (YYYY-mm-dd-HH-MM-SS)",
)

args, unknown = parser.parse_known_args()

level = logging.DEBUG if args.debug else logging.INFO
format = "%(asctime)s - %(message)s"
datefmt = "%H:%M:%S"
logging.basicConfig(level=level, format=format, datefmt=datefmt)

###
setup = mn.Setup()
timestep = float(setup.config("timestep"))

out_p = setup.publishContOutput("out")
out = np.array([0.0], dtype=np.double)
out_p.map(out)

inp_p = setup.publishContInput("in")
readout = np.zeros(1, dtype=np.double)
inp_p.map(readout)

runtime = setup.runtime(timestep)
###

AIPong(args.out_dir).run_games(max_runs=args.runs)