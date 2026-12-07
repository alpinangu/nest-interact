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

import os
import sys
from pathlib import Path

import mpi4py

# The C++ library manages MPI initialization and finalization.
mpi4py.rc.initialize = False
mpi4py.rc.finalize = False

if sys.platform == "linux":
    flags = sys.getdlopenflags()
    try:
        sys.setdlopenflags(os.RTLD_NOW | os.RTLD_GLOBAL)
        from .pyinteract import *
    finally:
        sys.setdlopenflags(flags)
else:
    from .pyinteract import *

from .launch import launch
from .environment import Environment

_package_dir = Path(__file__).resolve().parent

cmake_prefix_path = str(_package_dir)
cmake_package_dir = str(_package_dir / "lib" / "cmake" / "NESTInteract")