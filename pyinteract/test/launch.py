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

import sys

import interact
from interact.config import InteractConfig

import yaml

# Usage: mpirun -np <total np> python launch.py [config.yaml]
config_file = sys.argv[1] if len(sys.argv) > 1 else "event.yaml"

with open(config_file) as f:
    config_yaml = yaml.safe_load(f)

config_interact = InteractConfig.model_validate(config_yaml)

interact.launch(config_interact)