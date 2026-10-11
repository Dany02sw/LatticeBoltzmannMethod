cmake_minimum_required(VERSION 3.25)
project(LBM CXX)

option(BUILD_TESTING    "Build test suite"      OFF)
option(BUILD_BENCHMARKS "Build benchmark suite" OFF)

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
toolbox_setup_project()

if(BUILD_TESTING)
    enable_testing()
endif()

# ─── Library ─────────────────────────────────────────────────────────────────
add_library(lbm_core INTERFACE)

target_include_directories(lbm_core INTERFACE
    $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/include>
)

target_link_libraries(lbm_core INTERFACE toolbox)
toolbox_link_parallelism(lbm_core)

if(BUILD_TESTING AND EXISTS ${CMAKE_SOURCE_DIR}/test/CMakeLists.txt)
    list(APPEND CMAKE_MODULE_PATH ${Catch2_SOURCE_DIR}/extras)
    include(Catch)
    add_subdirectory(test)
endif()

if(BUILD_BENCHMARKS AND EXISTS ${CMAKE_SOURCE_DIR}/benchmark/CMakeLists.txt)
    add_subdirectory(benchmark)
endif()

if(EXISTS ${CMAKE_SOURCE_DIR}/simulations/CMakeLists.txt)
    add_subdirectory(simulations)
endif()

toolbox_print_summary()