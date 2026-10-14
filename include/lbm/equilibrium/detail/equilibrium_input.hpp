#pragma once

#include <lbm/types.hpp>

namespace lbm::equilibrium::detail {

    struct NodalInput {
        Real rho;
        Real u2;
    };

    struct PopulationInput {
        Real w;
        Real cu;
    };

} // namespace lbm::equilibrium::detail