CPMAddPackage(
    NAME Toolbox
    GIT_REPOSITORY https://github.com/Dany02sw/Toolbox.git
    GIT_TAG v0.3.6
    OPTIONS
        "TOOLBOX_BUILD_CPP ON"
)

list(APPEND CMAKE_MODULE_PATH "${Toolbox_SOURCE_DIR}/cmake")


# --- Catch2v3 (testing framework) --------------------------------------------
# Only fetched when the test suite is actually built.
if(BUILD_TESTING)
    CPMAddPackage(
        NAME Catch2
        GITHUB_REPOSITORY catchorg/Catch2
        GIT_TAG v3.7.1
    )
endif()


# --- Google Benchmark (microbenchmarking) ------------------------------------
# Only fetched when benchmarks are actually built.
if(BUILD_BENCHMARKS)
    CPMAddPackage(
        NAME benchmark
        GITHUB_REPOSITORY google/benchmark
        GIT_TAG v1.9.5
        OPTIONS
            "BENCHMARK_ENABLE_TESTING OFF"
            "BENCHMARK_ENABLE_INSTALL OFF"
            "BENCHMARK_ENABLE_GTEST_TESTS OFF"
            "BENCHMARK_ENABLE_WERROR OFF"
    )
endif()
