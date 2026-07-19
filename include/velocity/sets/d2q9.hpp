#pragma once

#include <array>

#include <alias.hpp>
#include <velocity/detail/check.hpp>

namespace lbm::velocity{
    
    /**
     * D2Q9 velocity set — 2D, 9 directions.
     *
     * Index layout:
     *   6  2  5
     *   3  0  1
     *   7  4  8
     */
    struct D2Q9 {
        static constexpr Dim         D   = 2;
        static constexpr LatticeSize Q   = 9;
        static constexpr Real        CS2 = 1.0/3.0;

        static constexpr std::array<Real, 9> weights = {
            4.0/9,
            1.0/9,  1.0/9,  1.0/9,  1.0/9,
            1.0/36, 1.0/36, 1.0/36, 1.0/36
        };

        static constexpr std::array<DirComp, 9>  cx  = { 0, 1, 0,-1, 0, 1,-1,-1, 1 };
        static constexpr std::array<DirComp, 9>  cy  = { 0, 0, 1, 0,-1, 1, 1,-1,-1 };
        static constexpr std::array<PopIndex, 9> opp = { 0, 3, 4, 1, 2, 7, 8, 5, 6 };

        static_assert(detail::checkOpposite2D<Q>(cx, cy, opp), "Error: opposite velocities do not match!");
        static_assert(detail::checkWeightsBounds<Q>(weights),  "Error: weights out of bounds!");
        static_assert(detail::checkWeightsSum<Q>(weights),     "Error: weights do not sum to 1.0!");
    };

} // namespace lbm::velocity
