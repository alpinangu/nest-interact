#  This file is part of NEST Interact.
#  Copyright (C) 2026 The NEST Initiative
#
#  This file is derived from MUSIC (https://github.com/INCF/MUSIC).
#  Modified by The NEST Initiative in 2026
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

cdef extern from "mpi_compat.h":
    pass

cimport mpi4py.MPI as MPI

from cpython.buffer cimport (
    Py_buffer,
    PyBUF_WRITABLE,
    PyBUF_FORMAT,
    PyBUF_ANY_CONTIGUOUS,
    PyObject_CheckBuffer,
    PyObject_GetBuffer,
    PyBuffer_Release,
)
from cpython.unicode cimport (
    PyUnicode_FromString as PyUnicodeString_FromString,
)


cdef class Buffer(object):
    cdef Py_buffer pybuf
    cdef MPI.Datatype dtype
    cdef Py_ssize_t items