cmake_minimum_required(VERSION 3.20)
project(LBM CXX)

# ─── Language standard ────────────────────────────────────────────────────────
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ─── Output directories ───────────────────────────────────────────────────────
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# ─── Options ─────────────────────────────────────────────────────────────────
option(USE_MPI    "Enable distributed parallelism via OpenMPI" OFF)
option(USE_OPENMP "Enable shared-memory parallelism via OpenMP" OFF)

# ─── Sources ─────────────────────────────────────────────────────────────────
add_executable(lbm src/main.cpp)

target_include_directories(lbm PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/config
)

# ─── Compiler flags ──────────────────────────────────────────────────────────
target_compile_options(lbm PRIVATE -Wall -Wextra)

if(CMAKE_BUILD_TYPE STREQUAL "Release")
    target_compile_options(lbm PRIVATE -O3 -march=native -ffast-math)
endif()

# ─── MPI ─────────────────────────────────────────────────────────────────────
if(USE_MPI)
    find_package(MPI REQUIRED COMPONENTS CXX)
    target_link_libraries(lbm PRIVATE MPI::MPI_CXX)
    target_compile_definitions(lbm PRIVATE USE_MPI)
    message(STATUS "MPI enabled — ${MPI_CXX_COMPILER}")
endif()

# ─── OpenMP ──────────────────────────────────────────────────────────────────
if(USE_OPENMP)
    find_package(OpenMP REQUIRED COMPONENTS CXX)
    target_link_libraries(lbm PRIVATE OpenMP::OpenMP_CXX)
    target_compile_definitions(lbm PRIVATE USE_OPENMP)
    message(STATUS "OpenMP enabled — version ${OpenMP_CXX_VERSION}")
endif()

# ─── Summary ─────────────────────────────────────────────────────────────────
message(STATUS "Build type : ${CMAKE_BUILD_TYPE}")
message(STATUS "MPI        : ${USE_MPI}")
message(STATUS "OpenMP     : ${USE_OPENMP}")
message(STATUS "Binaries   : ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}")