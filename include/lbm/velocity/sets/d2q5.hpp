#pragma once

#include <array>

#include <lbm/types.hpp>
#include <lbm/velocity/detail/check.hpp>

namespace lbm::velocity {

    namespace detail {
    
        /**
         * Literal weights for D2Q5
         */
        struct D2Q5Weights {
            static constexpr Real rest      = Real(1)/3;
            static constexpr Real cartesian = Real(1)/6;
        };
    
    } // namespace detail

    /**
     * D2Q5 velocity set — 2D, 5 directions.
     * Used for scalar transport (advection-diffusion, temperature).
     *
     * Index layout:
     *   2
     * 3 0 1
     *   4
     */
    struct D2Q5 {

        using W = detail::D2Q5Weights;

        static constexpr Dim         D   = 2;
        static constexpr LatticeSize Q   = 5;
        static constexpr Real        CS2 = Real(1)/3;
        
        static constexpr std::array<Real, 5> weights = {
            W::rest,
            W::cartesian, W::cartesian, W::cartesian, W::cartesian
        };
        static constexpr std::array<DirComp,  5> cx  = { 0, 1, 0,-1, 0 };
        static constexpr std::array<DirComp,  5> cy  = { 0, 0, 1, 0,-1 };
        static constexpr std::array<PopIndex, 5> opp = { 0, 3, 4, 1, 2 };

        static_assert(detail::checkOpposite2D<Q>(cx, cy, opp), "Error: opposite velocities do not match!");
        static_assert(detail::checkWeightsBounds<Q>(weights),  "Error: weights out of bounds!");
        static_assert(detail::checkWeightsSum<Q>(weights),     "Error: weights do not sum to 1.0!");
    };

} // namespace lbm::velocity