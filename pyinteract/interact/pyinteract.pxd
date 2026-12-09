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

cdef extern from "interact_c.h":
    pass

cimport mpi4py.MPI as MPI
from mpi4py.libmpi cimport *

from cpython.ref cimport PyObject
from libc.stddef cimport size_t
from libcpp cimport bool as cbool
from libcpp.string cimport string
from libcpp.vector cimport vector

###########################################################

cdef extern from "nest_interact/predict_rank.h" namespace "nest_interact":
    cdef int CPredictRank "nest_interact::predictRank" (int, char**)

cdef extern from "nest_interact/message.h" namespace "nest_interact":
    cdef cppclass CMessageHandler "nest_interact::MessageHandler":
        pass

cdef extern from "interact_c.h" namespace "nest_interact":
    cdef cppclass CEventHandler "nest_interact::EventHandler":
        pass
    cdef cppclass CEHLocal "nest_interact::EHLocal"(CEventHandler):
        CEHLocal(PyObject*)
    cdef cppclass CEHGlobal "nest_interact::EHGlobal"(CEventHandler):
        CEHGlobal(PyObject*)
    cdef cppclass CMHandler "nest_interact::MHandler"(CMessageHandler):
        CMHandler(PyObject*, cbool)

cdef extern from "nest_interact/event.h" namespace "nest_interact":
    cdef cppclass CEventHandlerGlobalIndex "nest_interact::EventHandlerGlobalIndex":
        pass
    cdef cppclass CEventHandlerLocalIndex "nest_interact::EventHandlerLocalIndex":
        pass
    cdef cppclass CEventHandlerPtr "nest_interact::EventHandlerPtr":
        pass

cdef extern from "nest_interact/data_map.h" namespace "nest_interact":
    cdef cppclass CDataMap "nest_interact::DataMap":
        pass

cdef extern from "nest_interact/index_map.h" namespace "nest_interact":
    cdef cppclass CIndex "nest_interact::Index":
        int WILDCARD_MAX
    ctypedef enum IndexType "nest_interact::Index::Type":
            IndexGLOBAL "nest_interact::Index::GLOBAL",
            IndexLOCAL "nest_interact::Index::LOCAL"

    cdef cppclass GlobalIndex(CIndex):
        GlobalIndex(int)

    cdef cppclass LocalIndex(CIndex):
        LocalIndex(int)

    cdef cppclass CIndexMap "nest_interact::IndexMap":
        pass

cdef extern from "nest_interact/permutation_index.h" namespace "nest_interact":
    cdef cppclass PermutationIndex(CIndexMap):
        PermutationIndex(GlobalIndex*, int)

cdef extern from "nest_interact/linear_index.h" namespace "nest_interact":
    cdef cppclass LinearIndex(CIndexMap):
        LinearIndex(GlobalIndex, int)

cdef extern from "nest_interact/array_data.h" namespace "nest_interact":
    cdef cppclass CArrayData "nest_interact::ArrayData"(CDataMap):
        CArrayData(void*, MPI_Datatype, int, int)
        CArrayData(void*, MPI_Datatype, CIndexMap*)

cdef extern from "nest_interact/port.h" namespace "nest_interact":
    cdef cppclass CPort "nest_interact::Port":
        cbool isConnected()
        cbool hasWidth()
        int width()

    cdef cppclass CContInputPort "nest_interact::ContInputPort"(CPort):
        pass

    cdef cppclass CContOutputPort "nest_interact::ContOutputPort"(CPort):
        pass

    cdef cppclass CEventInputPort "nest_interact::EventInputPort"(CPort):
        pass

    cdef cppclass CEventOutputPort "nest_interact::EventOutputPort"(CPort):
        void insertEvents(const double*, const int*, size_t, IndexType) nogil

    cdef cppclass CMessageInputPort "nest_interact::MessageInputPort"(CPort):
        pass

    cdef cppclass CMessageOutputPort "nest_interact::MessageOutputPort"(CPort):
        void insertMessage(double, void*, size_t)

# Downcast from the virtual Port base to a concrete port type.
cdef extern from *:
    CContInputPort* dc_CContInputPort \
        "dynamic_cast<nest_interact::ContInputPort*>"(CPort*)
    CContOutputPort* dc_CContOutputPort \
        "dynamic_cast<nest_interact::ContOutputPort*>"(CPort*)
    CEventInputPort* dc_CEventInputPort \
        "dynamic_cast<nest_interact::EventInputPort*>"(CPort*)
    CEventOutputPort* dc_CEventOutputPort \
        "dynamic_cast<nest_interact::EventOutputPort*>"(CPort*)
    CMessageInputPort* dc_CMessageInputPort \
        "dynamic_cast<nest_interact::MessageInputPort*>"(CPort*)
    CMessageOutputPort* dc_CMessageOutputPort \
        "dynamic_cast<nest_interact::MessageOutputPort*>"(CPort*)

cdef extern from "nest_interact/setup.h" namespace "nest_interact":
    cdef cppclass CSetup "nest_interact::Setup":
        CSetup(int&, char**&) except +
        CSetup(int&, char**&, int, int*) except +

        cbool config(string, string*)

        CContInputPort*     publishContInput(string)
        CContOutputPort*    publishContOutput(string)
        CEventInputPort*    publishEventInput(string)
        CEventOutputPort*   publishEventOutput(string)
        CMessageInputPort*  publishMessageInput(string)
        CMessageOutputPort* publishMessageOutput(string)

cdef extern from "nest_interact/runtime.h" namespace "nest_interact":
    cdef cppclass CRuntime "nest_interact::Runtime":
        CRuntime(CSetup*, double) except +
        void finalize()
        double time()
        void tick()

cdef extern from "interact_c.h" namespace "nest_interact":
    cdef inline MPI_Comm communicator(CSetup*)
    cdef inline MPI_Comm communicator(CRuntime*)
    cdef inline cbool tick(CRuntime*) except False
    cdef inline CEventHandlerPtr getEventHandlerPtr(IndexType, CEventHandler*)

    cdef inline void mapImpl "nest_interact::Implementer::mapImpl" (
        CContInputPort*, CDataMap*, double, int, cbool)
    cdef inline void mapImpl "nest_interact::Implementer::mapImpl" (
        CContOutputPort*, CDataMap*, int)
    cdef inline void mapImpl "nest_interact::Implementer::mapImpl" (
        CEventInputPort*, CIndexMap*, IndexType,
        CEventHandlerPtr, double, int)
    cdef inline void mapImpl "nest_interact::Implementer::mapImpl" (
        CEventOutputPort*, CIndexMap*, IndexType, int)
    cdef inline void insertEventImpl "nest_interact::Implementer::insertEventImpl" (
        CEventOutputPort*, double, int)
    cdef inline void mapImpl "nest_interact::Implementer::mapImpl" (
        CMessageInputPort*, CMessageHandler*, double, int)
    cdef inline void mapImpl "nest_interact::Implementer::mapImpl" (
        CMessageOutputPort*, int)
    cdef inline void insertMessage "nest_interact::Implementer::insertMessage" (
        CMessageOutputPort*, double t, void*, size_t)

    cdef cbool pythonError
    cdef PyObject* etype
    cdef PyObject* evalue
    cdef PyObject* etraceback


###########################################################

cdef class Setup(object):
    cdef CSetup* ptr
    cdef list argv
    cdef int provided
    cdef readonly MPI.Intracomm comm
    cdef set ports

    cdef null(self)
    cpdef MPI.Intracomm getcomm(self)

###########################################################

cdef class Runtime(object):
    cdef CRuntime* ptr
    cdef readonly MPI.Intracomm comm
    cdef set ports
    cdef int isFinalized

###########################################################

cdef class Port(object):
    cdef CPort* ptr
    cpdef object null(self)

cdef class ContInputPort(Port):
    pass

cdef class ContOutputPort(Port):
    pass

cdef class EventInputPort(Port):
    cdef set events
    cpdef object null(self)

cdef class EventOutputPort(Port):
    pass

cdef class MessageInputPort(Port):
    cdef set events
    cpdef object null(self)

cdef class MessageOutputPort(Port):
    cdef bint pickled

##########################################################

from interact.pybuffer cimport Buffer


cdef class DataMap(object):
    cdef CDataMap* ptr
    cdef Buffer buf

cdef class IndexMap(object):
    cdef CIndexMap* ptr
    cdef Buffer buf

cdef class EventHandler:
    cdef CEventHandler* ptr
    cdef object func

cdef class MessageHandler:
    cdef CMessageHandler* ptr
    cdef object func

cdef cbool EventCallback "nest_interact::EventCallback" ( \
  PyObject*, double, IndexType, int) except False

cdef cbool MessageCallback "nest_interact::MessageCallback" ( \
  PyObject*, double, void*, size_t, cbool) except False

###########################################################

cdef extern from "nest_interact/encoder.h" namespace "nest_interact":
    ctypedef vector[vector[double]] EncodedSpikeTrains

    cdef cppclass CEncoderHandler "nest_interact::EncoderHandler":
        EncodedSpikeTrains operator()(const double*, size_t)

cdef extern from "nest_interact/encoder_runner.h" namespace "nest_interact":
    cdef cppclass CEncoderRunner "nest_interact::EncoderRunner":
        CEncoderRunner(CEncoderHandler*)
        void run(int, char**)

cdef extern from "interact_c.h" namespace "nest_interact":
    cdef cppclass CEHandler "nest_interact::EHandler"(CEncoderHandler):
        CEHandler(PyObject*)

    cdef inline EncodedSpikeTrains callEncoderHandler(
        CEncoderHandler*,
        const double*,
        size_t)

cdef class EncoderHandler:
    cdef CEncoderHandler* ptr
    cdef object func

cdef cbool EncoderCallback "nest_interact::EncoderCallback" (
    PyObject*,
    const double*,
    size_t,
    EncodedSpikeTrains*
) except False

###########################################################

cdef extern from "nest_interact/decoder.h" namespace "nest_interact":
    cdef cppclass CDecodedSpike "nest_interact::DecodedSpike":
        int id
        double t
        CDecodedSpike(int, double)

    ctypedef vector[CDecodedSpike] DecodedSpikes
    ctypedef double DecodedAction

    cdef cppclass CDecoderHandler "nest_interact::DecoderHandler":
        DecodedAction operator()(const DecodedSpikes&)

cdef extern from "interact_c.h" namespace "nest_interact":
    cdef cppclass CDHandler "nest_interact::DHandler"(CDecoderHandler):
        CDHandler(PyObject*)

    cdef inline DecodedAction callDecoderHandler(
        CDecoderHandler*,
        const DecodedSpikes*
    )

cdef extern from "nest_interact/decoder_runner.h" namespace "nest_interact":
    cdef cppclass CDecoderRunner "nest_interact::DecoderRunner":
        CDecoderRunner(CDecoderHandler*)
        void run(int, char**) except +

cdef class DecoderHandler:
    cdef CDecoderHandler* ptr
    cdef object func

cdef cbool DecoderCallback "nest_interact::DecoderCallback" (
    PyObject*,
    const DecodedSpikes&,
    DecodedAction*
) except False
