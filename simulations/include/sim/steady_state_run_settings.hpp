#pragma once

#include <lbm/types.hpp>


namespace sim {

    struct SteadyStateRunSettings {
        lbm::Real      tol            = lbm::Real(1e-9);
        lbm::Iteration check_every    = lbm::Iteration(1e4);
        lbm::Iteration log_every      = lbm::Iteration(1e8);
        lbm::Iteration max_it_base    = lbm::Iteration(1e4);
    };

} // namespace sim