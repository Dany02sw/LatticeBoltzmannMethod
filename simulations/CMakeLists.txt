add_library(sim_core INTERFACE)
target_include_directories(sim_core INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_subdirectory(plane_poiseuille_2d)
add_subdirectory(plane_poiseuille_3d)
add_subdirectory(couette_2d)
add_subdirectory(lid_cavity_2d)
add_subdirectory(duct)