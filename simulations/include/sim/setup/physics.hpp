#pragma once

#include <lbm/types.hpp>

namespace sim::setup {

    template <lbm::Dim D>
    struct Physics {
        lbm::Real Re;
        lbm::Real rho_0 = lbm::Real(1);
    };

} // namespace sim::setup