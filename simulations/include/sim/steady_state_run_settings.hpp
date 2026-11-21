#pragma once

#include <lbm/types.hpp>


namespace sim {

    struct SteadyStateRunSettings {
        lbm::Real      tol;
        lbm::Iteration check_every;
        lbm::Iteration log_every;
        lbm::Iteration max_it;
    };

} // namespace sim