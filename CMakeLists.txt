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

cmake_minimum_required(VERSION 3.19)

project(
  NESTInteract
  VERSION 1.0
  LANGUAGES CXX
)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(MPI REQUIRED COMPONENTS CXX)

if(SKBUILD)
  set(python_build_default ON)
else()
  set(python_build_default OFF)
endif()
option(NESTInteract_BUILD_PYTHON "Build the interact Python package" ${python_build_default})

option(NESTInteract_BUILD_DOCS "Build the C++ developer documentation with Doxygen" OFF)
if(NESTInteract_BUILD_DOCS)
  find_package(Doxygen REQUIRED COMPONENTS dot)
  configure_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/doc/Doxyfile.in"
    "${CMAKE_CURRENT_BINARY_DIR}/doc/Doxyfile"
    @ONLY
  )
  add_custom_target(docs
    COMMAND Doxygen::doxygen "${CMAKE_CURRENT_BINARY_DIR}/doc/Doxyfile"
    WORKING_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/doc"
    COMMENT "Generating C++ API documentation with Doxygen"
    VERBATIM
  )
endif()

add_subdirectory(interact)
if(NESTInteract_BUILD_PYTHON)
  add_subdirectory(pyinteract)
endif()

set(NESTInteract_CMAKE_INSTALL_DIR
    "${CMAKE_INSTALL_LIBDIR}/cmake/NESTInteract"
)

install(
  EXPORT NESTInteractTargets
  FILE NESTInteractTargets.cmake
  NAMESPACE NESTInteract::
  DESTINATION "${NESTInteract_CMAKE_INSTALL_DIR}"
)

configure_package_config_file(
  "${CMAKE_CURRENT_SOURCE_DIR}/cmake/NESTInteractConfig.cmake.in"
  "${CMAKE_CURRENT_BINARY_DIR}/NESTInteractConfig.cmake"

  INSTALL_DESTINATION
    "${NESTInteract_CMAKE_INSTALL_DIR}"
)

write_basic_package_version_file(
  "${CMAKE_CURRENT_BINARY_DIR}/NESTInteractConfigVersion.cmake"

  VERSION
    "${PROJECT_VERSION}"

  COMPATIBILITY
    SameMajorVersion
)

install(
  FILES
    "${CMAKE_CURRENT_BINARY_DIR}/NESTInteractConfig.cmake"
    "${CMAKE_CURRENT_BINARY_DIR}/NESTInteractConfigVersion.cmake"

  DESTINATION
    "${NESTInteract_CMAKE_INSTALL_DIR}"
)