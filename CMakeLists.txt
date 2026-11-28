cmake_minimum_required(VERSION 3.25)
project(LBM CXX)

if(NOT DEFINED CPM_SOURCE_CACHE)
    set(CPM_SOURCE_CACHE "${CMAKE_SOURCE_DIR}/lib" CACHE PATH
        "Directory where CPM caches fetched dependency sources")
endif()

include(cmake/CPM.cmake)
include(cmake/Dependencies.cmake)
include(${CMAKE_SOURCE_DIR}/cmake/LbmUtilities.cmake)

include(CommonSettings)
include(CompilerFlags)
include(Parallelism)
include(Utilities)
include(ExecutablesUtilities)
include(SubdirectoriesUtilities)
toolbox_setup_project()

# ─── Library ─────────────────────────────────────────────────────────────────
toolbox_add_interface_library(lbm_core ${CMAKE_SOURCE_DIR}/include)
target_link_libraries(lbm_core INTERFACE toolbox)
toolbox_link_parallelism(lbm_core)

toolbox_enable_subdirectory(simulations)

toolbox_print_summary()