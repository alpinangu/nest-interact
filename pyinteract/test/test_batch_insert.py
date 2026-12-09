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
Run the batch insert test (batch.yaml) under MPI.

The MPI launcher defaults to mpirun; set MPIRUN to override it, for example
MPIRUN="mpirun --oversubscribe" with Open MPI on a machine with few cores.
"""

import os
import shlex
import shutil
import subprocess
import sys
from pathlib import Path

import pytest

HERE = Path(__file__).resolve().parent
MPIRUN = shlex.split(os.environ.get("MPIRUN", "mpirun"))


@pytest.mark.skipif(shutil.which(MPIRUN[0]) is None, reason="no MPI launcher")
def test_batch_insert_delivers_every_event():
    proc = subprocess.run(
        [*MPIRUN, "-np", "4", sys.executable, "launch.py", "batch.yaml"],
        cwd=HERE,
        capture_output=True,
        text=True,
        timeout=300,
    )
    log = proc.stdout + proc.stderr
    assert proc.returncode == 0, log
    assert log.count("batchlogger rank") == 2, log
    assert "FAIL" not in log, log
    assert log.count(": OK, received all") == 2, log
