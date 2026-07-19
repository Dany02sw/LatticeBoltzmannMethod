#pragma once

#include "velocity/detail/check_weights.hpp"
#include <array>

#include <alias.hpp>
#include <velocity/detail/check.hpp>

namespace lbm::velocity{

    /**
     * D1Q3 velocity set — 1D, 3 directions.
     * 
     * Index layout:
     * 2 0 1
     *
     */
    struct D1Q3 {
        static constexpr Dim         D   = 1;
        static constexpr LatticeSize Q   = 3;
        static constexpr Real        CS2 = 1.0/3.0;
        
        static constexpr std::array<Real, 3> weights = {
            2.0/3,
            1.0/6, 1.0/6
        };
        static constexpr std::array<DirComp,  3> cx  = { 0, 1,-1 };
        static constexpr std::array<PopIndex, 3> opp = { 0, 2, 1 };

        static_assert(detail::checkOpposite1D<Q>(cx, opp),    "Error: opposite velocities do not match!");
        static_assert(detail::checkWeightsBounds<Q>(weights), "Error: weights out of bounds!");
        static_assert(detail::checkWeightsSum<Q>(weights),    "Error: weights do not sum to 1.0!");
    };

} // namespace lbm::velocity
