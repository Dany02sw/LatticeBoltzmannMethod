#pragma once

#include <lbm/types.hpp>

namespace sim {

    struct LatticeInstanceParams {
        lbm::Coord     n;
        lbm::Real      u;
        lbm::Real      nu;
        lbm::Iteration max_it;
    };

} // namespace sim