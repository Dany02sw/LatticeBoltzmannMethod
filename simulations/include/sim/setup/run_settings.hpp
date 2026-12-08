#pragma once

#include <lbm/types.hpp>


namespace sim::setup {

    struct SteadyStateRunSettings {
        lbm::Real      tol;
        lbm::Iteration check_every;
        lbm::Iteration log_every;
    };

    struct PlateauSteadyStateRunSettings {
        lbm::Real      plateau_tol;
        lbm::Iteration lookback;
        lbm::Iteration check_every;
        lbm::Iteration log_every;
    };

    struct NoRunSettings{};

} // namespace sim::setup