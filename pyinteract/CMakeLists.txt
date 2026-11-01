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

find_package(Python REQUIRED COMPONENTS Interpreter Development.Module)

# Check the build dependencies and locate mpi4py's headers.
execute_process(
  COMMAND "${Python_EXECUTABLE}" -c
          "import Cython; import mpi4py; print(mpi4py.get_include())"
  RESULT_VARIABLE python_dependencies_status
  OUTPUT_VARIABLE mpi4py_include_dir
  ERROR_VARIABLE python_dependencies_error
  OUTPUT_STRIP_TRAILING_WHITESPACE
)
if(NOT python_dependencies_status EQUAL 0)
  message(FATAL_ERROR
    "Cython and mpi4py must be installed for ${Python_EXECUTABLE}:\n"
    "${python_dependencies_error}"
  )
endif()

if(SKBUILD)
  # pyproject.toml sets the CMake installation prefix to the wheel's interact/.
  set(python_install_dir ".")
else()
  set(NESTInteract_PYTHON_INSTALL_DIR
      "${CMAKE_INSTALL_LIBDIR}/python${Python_VERSION_MAJOR}.${Python_VERSION_MINOR}/site-packages/interact"
      CACHE PATH "Python package destination relative to CMAKE_INSTALL_PREFIX")
  set(python_install_dir "${NESTInteract_PYTHON_INSTALL_DIR}")
endif()

set(binding_source_dir "${CMAKE_CURRENT_SOURCE_DIR}/interact")
set(binding_dependencies
  "${binding_source_dir}/pyinteract.pxd"
  "${binding_source_dir}/pybuffer.pxd"
  "${binding_source_dir}/interact_c.h"
  "${binding_source_dir}/mpi_compat.h"
)

foreach(module IN ITEMS pyinteract pybuffer)
  set(generated_source "${CMAKE_CURRENT_BINARY_DIR}/${module}.cpp")
  add_custom_command(
    OUTPUT "${generated_source}"
    COMMAND "${Python_EXECUTABLE}" -m cython --cplus -3
            --module-name "interact.${module}"
            -I "${CMAKE_CURRENT_SOURCE_DIR}"
            --output-file "${generated_source}"
            "${binding_source_dir}/${module}.pyx"
    DEPENDS "${binding_source_dir}/${module}.pyx" ${binding_dependencies}
    COMMENT "Generating C++ for interact.${module}"
    VERBATIM
  )

  Python_add_library(${module} MODULE WITH_SOABI "${generated_source}")
  target_include_directories(${module} PRIVATE
    "${binding_source_dir}"
    "${mpi4py_include_dir}"
  )
  target_link_libraries(${module} PRIVATE MPI::MPI_CXX)
  install(TARGETS ${module}
    LIBRARY DESTINATION "${python_install_dir}"
    RUNTIME DESTINATION "${python_install_dir}"
  )
endforeach()

target_link_libraries(pyinteract PRIVATE nest-interact)

# Find the bundled C++ library after installation, without LD_LIBRARY_PATH.
get_filename_component(python_install_path "${python_install_dir}"
  ABSOLUTE BASE_DIR "${CMAKE_INSTALL_PREFIX}")
get_filename_component(library_install_path "${CMAKE_INSTALL_LIBDIR}"
  ABSOLUTE BASE_DIR "${CMAKE_INSTALL_PREFIX}")
file(RELATIVE_PATH library_relative_path
  "${python_install_path}" "${library_install_path}")
if(APPLE)
  set_property(TARGET pyinteract PROPERTY INSTALL_RPATH
    "@loader_path/${library_relative_path}")
elseif(UNIX)
  set_property(TARGET pyinteract PROPERTY INSTALL_RPATH
    "$ORIGIN/${library_relative_path}")
endif()

install(DIRECTORY "${binding_source_dir}/"
  DESTINATION "${python_install_dir}"
  FILES_MATCHING
    PATTERN "*.py"
    PATTERN "*.pxd"
    PATTERN "*.h"
)
