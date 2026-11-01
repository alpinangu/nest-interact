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

# distutils: language = c++

from mpi4py import MPI

###########################################################

cdef dict TypeDict = {
    "?" : MPI.C_BOOL,
    "c" : MPI.CHAR,
    "b" : MPI.SIGNED_CHAR,
    "h" : MPI.SHORT,
    "i" : MPI.INT,
    "l" : MPI.LONG,
    "q" : MPI.LONG_LONG,
    "p" : MPI.AINT,
    "B" : MPI.UNSIGNED_CHAR,
    "H" : MPI.UNSIGNED_SHORT,
    "I" : MPI.UNSIGNED,
    "L" : MPI.UNSIGNED_LONG,
    "Q" : MPI.UNSIGNED_LONG_LONG,
    "f" : MPI.FLOAT,
    "d" : MPI.DOUBLE,
    "g" : MPI.LONG_DOUBLE,
    "Zf": MPI.C_FLOAT_COMPLEX,
    "Zd": MPI.C_DOUBLE_COMPLEX,
    "Zg": MPI.C_LONG_DOUBLE_COMPLEX,
    "F" : MPI.C_FLOAT_COMPLEX,
    "D" : MPI.C_DOUBLE_COMPLEX,
    "G" : MPI.C_LONG_DOUBLE_COMPLEX,
}

cdef object getformat(Py_buffer* pybuf):
    cdef object obj = <object> pybuf.obj

    # numpy.ndarray
    try: return obj.dtype.char
    except (AttributeError, TypeError): pass

    # array.array
    try: return obj.typecode
    except (AttributeError, TypeError): pass

    if pybuf.format is NULL: return "B"
    return PyUnicodeString_FromString(pybuf.format)

cdef int bufflags = PyBUF_ANY_CONTIGUOUS | PyBUF_WRITABLE | PyBUF_FORMAT

cdef class Buffer(object):
    def __cinit__(self, object data):
        if not PyObject_CheckBuffer(data):
            raise TypeError("object does not present buffer interface")

        cdef Py_buffer* pybuf = &self.pybuf
        PyObject_GetBuffer(data, pybuf, bufflags)
        self.dtype = TypeDict[getformat(pybuf)]
        self.items = pybuf.len // pybuf.itemsize

    def __dealloc__(self):
        PyBuffer_Release(&self.pybuf)