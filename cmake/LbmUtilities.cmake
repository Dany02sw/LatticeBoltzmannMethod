function(lbm_add target_name src_rel)
    toolbox_add_executable(${target_name} simulations ${src_rel} lbm_core)
endfunction()

function(lbm_add_test target_name src_rel)
    toolbox_add_test(${target_name} test ${src_rel} lbm_core)
endfunction()

function(lbm_add_google_benchmark target_name src_rel)
    toolbox_add_google_benchmark(${target_name} benchmark ${src_rel} lbm_core)
endfunction()

function(lbm_add_simulation target_name src_rel)
    toolbox_add_app(${target_name} ${src_rel} lbm_core sim_core ${ARGN})
endfunction()