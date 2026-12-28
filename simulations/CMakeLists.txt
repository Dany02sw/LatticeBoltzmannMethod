toolbox_add_interface_library(sim_core ${CMAKE_CURRENT_SOURCE_DIR}/include)

lbm_add_simulation(plane_poiseuille_2d poiseuille/plane/main_2d.cpp)
lbm_add_simulation(plane_poiseuille_3d poiseuille/plane/main_3d.cpp)
lbm_add_simulation(hagen_poiseuille    poiseuille/hagen/main.cpp)

lbm_add_simulation(couette_2d couette/main_2d.cpp)
lbm_add_simulation(couette_3d couette/main_3d.cpp)

lbm_add_simulation(mixed_couette_poiseuille_2d_pure_couette             mixed_couette_poiseuille/main_2d_pure_couette.cpp)
lbm_add_simulation(mixed_couette_poiseuille_2d_quarter_poiseuille       mixed_couette_poiseuille/main_2d_quarter_poiseuille.cpp)
lbm_add_simulation(mixed_couette_poiseuille_2d_half                     mixed_couette_poiseuille/main_2d_half.cpp)
lbm_add_simulation(mixed_couette_poiseuille_2d_three_quarter_poiseuille mixed_couette_poiseuille/main_2d_three_quarter_poiseuille.cpp)
lbm_add_simulation(mixed_couette_poiseuille_2d_pure_poiseuille          mixed_couette_poiseuille/main_2d_pure_poiseuille.cpp)
lbm_add_simulation(mixed_couette_poiseuille_3d_pure_couette             mixed_couette_poiseuille/main_3d_pure_couette.cpp)
lbm_add_simulation(mixed_couette_poiseuille_3d_quarter_poiseuille       mixed_couette_poiseuille/main_3d_quarter_poiseuille.cpp)
lbm_add_simulation(mixed_couette_poiseuille_3d_half                     mixed_couette_poiseuille/main_3d_half.cpp)
lbm_add_simulation(mixed_couette_poiseuille_3d_three_quarter_poiseuille mixed_couette_poiseuille/main_3d_three_quarter_poiseuille.cpp)
lbm_add_simulation(mixed_couette_poiseuille_3d_pure_poiseuille          mixed_couette_poiseuille/main_3d_pure_poiseuille.cpp)
lbm_add_simulation(mixed_couette_poiseuille_2d_suite                    mixed_couette_poiseuille/main_suite_2d.cpp)
lbm_add_simulation(mixed_couette_poiseuille_3d_suite                    mixed_couette_poiseuille/main_suite_3d.cpp)

lbm_add_simulation(lid_cavity_2d_re10_steady    lid_cavity/steady/main_2d_re10.cpp)
lbm_add_simulation(lid_cavity_2d_re100_steady   lid_cavity/steady/main_2d_re100.cpp)
lbm_add_simulation(lid_cavity_2d_re400_steady   lid_cavity/steady/main_2d_re400.cpp)
lbm_add_simulation(lid_cavity_2d_re1000_steady  lid_cavity/steady/main_2d_re1000.cpp)
lbm_add_simulation(lid_cavity_2d_re4000_steady  lid_cavity/steady/main_2d_re4000.cpp)
lbm_add_simulation(lid_cavity_2d_re10000_steady lid_cavity/steady/main_2d_re10000.cpp)
lbm_add_simulation(lid_cavity_2d_suite_steady   lid_cavity/steady/main_suite_2d.cpp)

lbm_add_simulation(lid_cavity_3d_re10_steady lid_cavity/steady/main_3d_re10.cpp)
lbm_add_simulation(lid_cavity_3d_unsteady    lid_cavity/unsteady/main_3d.cpp)

lbm_add_simulation(duct duct/main.cpp)

lbm_add_simulation(acoustic_wave_1d acoustic_wave/main_1d.cpp)

lbm_add_simulation(taylor_green_vortex_2d taylor_green_vortex/main_2d.cpp)
lbm_add_simulation(taylor_green_vortex_3d taylor_green_vortex/main_3d.cpp)

lbm_add_simulation(obstructed_duct_2d_circle_steady_low_re     obstructed_duct/steady/low_re/main_2d_circle.cpp)
lbm_add_simulation(obstructed_duct_2d_diamond_steady_low_re    obstructed_duct/steady/low_re/main_2d_diamond.cpp)
lbm_add_simulation(obstructed_duct_2d_square_steady_low_re     obstructed_duct/steady/low_re/main_2d_square.cpp)
lbm_add_simulation(obstructed_duct_3d_sphere_steady_low_re     obstructed_duct/steady/low_re/main_3d_sphere.cpp)
lbm_add_simulation(obstructed_duct_3d_octahedron_steady_low_re obstructed_duct/steady/low_re/main_3d_octahedron.cpp)
lbm_add_simulation(obstructed_duct_3d_cube_steady_low_re       obstructed_duct/steady/low_re/main_3d_cube.cpp)

lbm_add_simulation(obstructed_duct_2d_circle_steady_medium_re     obstructed_duct/steady/medium_re/main_2d_circle.cpp)
lbm_add_simulation(obstructed_duct_2d_diamond_steady_medium_re    obstructed_duct/steady/medium_re/main_2d_diamond.cpp)
lbm_add_simulation(obstructed_duct_2d_square_steady_medium_re     obstructed_duct/steady/medium_re/main_2d_square.cpp)
lbm_add_simulation(obstructed_duct_3d_sphere_steady_medium_re     obstructed_duct/steady/medium_re/main_3d_sphere.cpp)
lbm_add_simulation(obstructed_duct_3d_octahedron_steady_medium_re obstructed_duct/steady/medium_re/main_3d_octahedron.cpp)
lbm_add_simulation(obstructed_duct_3d_cube_steady_medium_re       obstructed_duct/steady/medium_re/main_3d_cube.cpp)

lbm_add_simulation(obstructed_duct_2d_circle_unsteady     obstructed_duct/unsteady/main_2d_circle.cpp)
lbm_add_simulation(obstructed_duct_2d_diamond_unsteady    obstructed_duct/unsteady/main_2d_diamond.cpp)
lbm_add_simulation(obstructed_duct_2d_square_unsteady     obstructed_duct/unsteady/main_2d_square.cpp)
lbm_add_simulation(obstructed_duct_3d_sphere_unsteady     obstructed_duct/unsteady/main_3d_sphere.cpp)
lbm_add_simulation(obstructed_duct_3d_octahedron_unsteady obstructed_duct/unsteady/main_3d_octahedron.cpp)
lbm_add_simulation(obstructed_duct_3d_cube_unsteady       obstructed_duct/unsteady/main_3d_cube.cpp)

lbm_add_simulation(report_reproduce report_reproduce/main.cpp)