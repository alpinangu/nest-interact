from libc.stddef cimport size_t
from libcpp cimport bool as cbool
from libcpp.string cimport string
from mpi4py.libmpi cimport MPI_Comm


cdef extern from "nest_interact/port.h" namespace "nest_interact":
    cdef cppclass CPort "nest_interact::Port":
        cbool isConnected() except +
        cbool hasWidth() except +
        int width() except +

    cdef cppclass CContInputPort "nest_interact::ContInputPort"(CPort):
        pass

    cdef cppclass CContOutputPort "nest_interact::ContOutputPort"(CPort):
        pass

    cdef cppclass CEventInputPort "nest_interact::EventInputPort"(CPort):
        pass

    cdef cppclass CEventOutputPort "nest_interact::EventOutputPort"(CPort):
        pass

    cdef cppclass CMessageInputPort "nest_interact::MessageInputPort"(CPort):
        pass

    cdef cppclass CMessageOutputPort "nest_interact::MessageOutputPort"(CPort):
        void insertMessage(double, void*, size_t) except +


cdef extern from "nest_interact/setup.h" namespace "nest_interact":
    cdef cppclass CSetup "nest_interact::Setup":
        CSetup(int&, char**&) except +
        CSetup(int&, char**&, int, int*) except +

        MPI_Comm communicator() except +

        cbool config(string, string*) except +

        CContInputPort*     publishContInput(string) except +
        CContOutputPort*    publishContOutput(string) except +
        CEventInputPort*    publishEventInput(string) except +
        CEventOutputPort*   publishEventOutput(string) except +
        CMessageInputPort*  publishMessageInput(string) except +
        CMessageOutputPort* publishMessageOutput(string) except +