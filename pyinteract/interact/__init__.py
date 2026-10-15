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

_package_dir = Path(__file__).resolve().parent

cmake_prefix_path = str(_package_dir)
cmake_package_dir = str(_package_dir / "lib" / "cmake" / "NESTInteract")