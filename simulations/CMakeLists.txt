toolbox_add_interface_library(sim_core ${CMAKE_CURRENT_SOURCE_DIR}/include)

lbm_add_simulation(plane_poiseuille_2d poiseuille/plane/main_2d.cpp)
lbm_add_simulation(plane_poiseuille_3d poiseuille/plane/main_3d.cpp)
lbm_add_simulation(hagen_poiseuille    poiseuille/hagen/main.cpp)

lbm_add_simulation(couette_2d couette/main_2d.cpp)
lbm_add_simulation(couette_3d couette/main_3d.cpp)

lbm_add_simulation(lid_cavity_2d       lid_cavity/main_2d.cpp)
lbm_add_simulation(lid_cavity_3d       lid_cavity/main_3d.cpp)
lbm_add_simulation(lid_cavity_suite_2d lid_cavity/main_suite_2d.cpp)
lbm_add_simulation(lid_cavity_suite_3d lid_cavity/main_suite_3d.cpp)

lbm_add_simulation(duct duct/main.cpp)

lbm_add_simulation(acoustic_wave_1d acoustic_wave/main_1d.cpp)

lbm_add_simulation(taylor_green_vortex_2d taylor_green_vortex/main_2d.cpp)
lbm_add_simulation(taylor_green_vortex_3d taylor_green_vortex/main_3d.cpp)

lbm_add_simulation(obstructed_duct_2d_circle_steady     obstructed_duct/steady/main_2d_circle.cpp)
lbm_add_simulation(obstructed_duct_2d_diamond_steady    obstructed_duct/steady/main_2d_diamond.cpp)
lbm_add_simulation(obstructed_duct_2d_square_steady     obstructed_duct/steady/main_2d_square.cpp)
lbm_add_simulation(obstructed_duct_3d_sphere_steady     obstructed_duct/steady/main_3d_sphere.cpp)
lbm_add_simulation(obstructed_duct_3d_octahedron_steady obstructed_duct/steady/main_3d_octahedron.cpp)
lbm_add_simulation(obstructed_duct_3d_cube_steady       obstructed_duct/steady/main_3d_cube.cpp)

lbm_add_simulation(obstructed_duct_2d_circle_unsteady     obstructed_duct/unsteady/main_2d_circle.cpp)
lbm_add_simulation(obstructed_duct_2d_diamond_unsteady    obstructed_duct/unsteady/main_2d_diamond.cpp)
lbm_add_simulation(obstructed_duct_2d_square_unsteady     obstructed_duct/unsteady/main_2d_square.cpp)
lbm_add_simulation(obstructed_duct_3d_sphere_unsteady     obstructed_duct/unsteady/main_3d_sphere.cpp)
lbm_add_simulation(obstructed_duct_3d_octahedron_unsteady obstructed_duct/unsteady/main_3d_octahedron.cpp)
lbm_add_simulation(obstructed_duct_3d_cube_unsteady       obstructed_duct/unsteady/main_3d_cube.cpp)