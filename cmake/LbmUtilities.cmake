function(lbm_add_simulation target_name src_rel)
    toolbox_add_app(${target_name} ${src_rel} lbm_core sim_core ${ARGN})
endfunction()