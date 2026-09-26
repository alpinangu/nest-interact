add_library(interact_common STATIC
  application_map.cpp
  connectivity.cpp
  error.cpp
  ioutils.cpp
)

set_target_properties(interact_common PROPERTIES
  POSITION_INDEPENDENT_CODE ON
)

target_include_directories(interact_common
  PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/..>
)

target_link_libraries(interact_common
  PRIVATE MPI::MPI_CXX
)

install(FILES
  application_map.h
  connectivity.h
  error.h
  ioutils.h
  DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}/interact-common"
)