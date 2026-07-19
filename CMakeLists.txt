cmake_minimum_required(VERSION 3.20)
project(LBM CXX)

# ─── Language standard ────────────────────────────────────────────────────────
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON) # <--- FOR clangd

# ─── Output directories ───────────────────────────────────────────────────────
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# ─── Options ─────────────────────────────────────────────────────────────────
option(USE_MPI    "Enable distributed parallelism via OpenMPI" OFF)
option(USE_OPENMP "Enable shared-memory parallelism via OpenMP" OFF)

# ─── Dependencies (found once, linked per-target below) ──────────────────────
if(USE_MPI)
    find_package(MPI REQUIRED COMPONENTS CXX)
    message(STATUS "MPI enabled — ${MPI_CXX_COMPILER}")
endif()

if(USE_OPENMP)
    find_package(OpenMP REQUIRED COMPONENTS CXX)
    message(STATUS "OpenMP enabled — version ${OpenMP_CXX_VERSION}")
endif()

# ─── Simulations ────────────────────────────────────────────────────────────
set(LBM_TESTS
    # poiseuille_1d
    poiseuille_2d
    # poiseuille_3d
    # lid_cavity
)

foreach(test_name ${LBM_TESTS})
    add_executable(${test_name} simulations/${test_name}/main.cpp)

    target_include_directories(${test_name} PRIVATE
        ${CMAKE_SOURCE_DIR}/include
    )

    target_compile_features(${test_name} PRIVATE cxx_std_23)

    # ─── Compiler flags ────────────────────────────────────────────────────
    target_compile_options(${test_name} PRIVATE -Wall -Wextra)

    if(CMAKE_BUILD_TYPE STREQUAL "Release")
        target_compile_options(${test_name} PRIVATE -O3 -march=native -ffast-math)
    endif()

    # ─── MPI ───────────────────────────────────────────────────────────────
    if(USE_MPI)
        target_link_libraries(${test_name} PRIVATE MPI::MPI_CXX)
        target_compile_definitions(${test_name} PRIVATE USE_MPI)
    endif()

    # ─── OpenMP ────────────────────────────────────────────────────────────
    if(USE_OPENMP)
        target_link_libraries(${test_name} PRIVATE OpenMP::OpenMP_CXX)
        target_compile_definitions(${test_name} PRIVATE USE_OPENMP)
    endif()

    # ─── params.json ───────────────────────────────────────────────────────
    if(EXISTS ${CMAKE_SOURCE_DIR}/src/${test_name}/params.json)
        configure_file(
            ${CMAKE_SOURCE_DIR}/src/${test_name}/params.json
            ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/${test_name}_params.json
            COPYONLY
        )
    endif()
endforeach()

# ─── Summary ─────────────────────────────────────────────────────────────────
message(STATUS "Build type : ${CMAKE_BUILD_TYPE}")
message(STATUS "MPI        : ${USE_MPI}")
message(STATUS "OpenMP     : ${USE_OPENMP}")
message(STATUS "Binaries   : ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}")