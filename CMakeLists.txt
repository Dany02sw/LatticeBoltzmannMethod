cmake_minimum_required(VERSION 3.25)
project(LBM CXX)

include(cmake/bootstrap/CpmSourceCache.cmake)
include(cmake/CPM.cmake)
include(cmake/Dependencies.cmake)
include(cmake/LbmUtilities.cmake)

include(CommonSettings)
include(CompilerFlags)
include(Parallelism)
include(Utilities)
include(ExecutablesUtilities)
include(SubdirectoriesUtilities)
toolbox_setup_project()

# ─── Library ─────────────────────────────────────────────────────────────────
toolbox_add_project_library(lbm_core ${CMAKE_CURRENT_SOURCE_DIR}/include)
toolbox_link_parallelism(lbm_core)

toolbox_enable_subdirectory(simulations)

toolbox_print_summary()