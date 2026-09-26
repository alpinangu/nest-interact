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