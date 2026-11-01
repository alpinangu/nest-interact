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

set(interact_sources
  src/array_data.cpp
  src/connection.cpp
  src/event_routing_map.cpp
  src/linear_index.cpp
  src/sampler.cpp
  src/subconnector.cpp
  src/BIFO.cpp
  src/connector.cpp
  src/FIBO.cpp
  src/mpi_utils.cpp
  src/scheduler_agent.cpp
  src/temporal.cpp
  src/clock.cpp
  src/distributor.cpp
  src/index_map_factory.cpp
  src/multibuffer.cpp
  src/scheduler.cpp
  src/collector.cpp
  src/index_map.cpp
  src/parse.cpp
  src/setup.cpp
  src/configuration.cpp
  src/event_router.cpp
  src/port.cpp
  src/spatial.cpp
  src/runtime.cpp
  src/permutation_index.cpp
  src/predict_rank.cpp
  src/mpidep.cpp
  src/ContInPort.cpp
  src/EventOutPort.cpp
  src/encoder_runner.cpp
  src/ContOutPort.cpp
  src/EventInPort.cpp
  src/decoder_runner.cpp
  src/application_map.cpp
  src/connectivity.cpp
  src/error.cpp
  src/ioutils.cpp
  )

add_library(nest-interact SHARED
${interact_sources}
)

set_target_properties(nest-interact PROPERTIES
EXPORT_NAME NESTInteract
)


target_include_directories(nest-interact
PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)


target_link_libraries(nest-interact
PUBLIC
    MPI::MPI_CXX
)


install(
TARGETS nest-interact
EXPORT NESTInteractTargets

ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)


install(
DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/include/
DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}

FILES_MATCHING
    PATTERN "*.h"
)