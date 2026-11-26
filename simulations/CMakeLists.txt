add_library(sim_core INTERFACE)
target_include_directories(sim_core INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include)

lbm_add_simulation(plane_poiseuille_2d poiseuille/plane/main_2d.cpp)
lbm_add_simulation(plane_poiseuille_3d poiseuille/plane/main_3d.cpp)

lbm_add_simulation(couette_2d couette/main_2d.cpp)
lbm_add_simulation(couette_3d couette/main_3d.cpp)

lbm_add_simulation(lid_cavity_2d       lid_cavity/main_2d.cpp)
lbm_add_simulation(lid_cavity_3d       lid_cavity/main_3d.cpp)
lbm_add_simulation(lid_cavity_suite_2d lid_cavity/main_suite_2d.cpp)
lbm_add_simulation(lid_cavity_suite_3d lid_cavity/main_suite_3d.cpp)

lbm_add_simulation(duct duct/main.cpp)