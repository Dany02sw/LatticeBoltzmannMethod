#pragma once

#include <lbm/types.hpp>


namespace sim::setup {

    struct SteadyStateRunSettings {
        lbm::Real      tol;
        lbm::Iteration check_every;
        lbm::Iteration log_every;
    };


    struct UnsteadyRunSettings {
        lbm::Iteration save_every;
        lbm::Iteration log_every;
    };


    struct NoRunSettings{};

} // namespace sim::setup