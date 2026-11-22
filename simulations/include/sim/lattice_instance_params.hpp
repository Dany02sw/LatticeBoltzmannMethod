#pragma once

#include <lbm/types.hpp>

namespace sim {

    struct LatticeRunParams {
        lbm::Coord     n;
        lbm::Real      u;
        lbm::Iteration max_it;
    };


    struct LatticeInstanceParams : LatticeRunParams {
        lbm::Real nu;
    };

} // namespace sim