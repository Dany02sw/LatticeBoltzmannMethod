#pragma once

#include <array>

#include <lbm/types.hpp>
#include <lbm/velocity/detail/check.hpp>

namespace lbm::velocity {

    namespace detail {
    
        /**
         * Literal weights for D3Q7 set
         */
        struct D3Q7Weights {
            static constexpr Real rest      = Real(1)/4;
            static constexpr Real cartesian = Real(1)/8;
        };
    
    } // namespace detail

    /**
     * D3Q7 velocity set — 3D, 7 directions.
     * Used for scalar transport (advection-diffusion, temperature).
     *
     * Index layout(xy | xz | yz):
     *   2    |   5   |   5
     * 3 0 1  | 3 0 1 | 4 0 2
     *   4    |   6   |   6
     */
    struct D3Q7 {

        using W = detail::D3Q7Weights;

        static constexpr Dim         D   = 3;
        static constexpr LatticeSize Q   = 7;
        static constexpr Real        CS2 = Real(1)/3;

        static constexpr std::array<Real, 7> weights = {
            W::rest,
            W::cartesian, W::cartesian, W::cartesian, W::cartesian,
            W::cartesian, W::cartesian
        };
        static constexpr std::array<DirComp,  7> cx  = { 0, 1, 0,-1, 0, 0, 0 };
        static constexpr std::array<DirComp,  7> cy  = { 0, 0, 1, 0,-1, 0, 0 };
        static constexpr std::array<DirComp,  7> cz  = { 0, 0, 0, 0, 0, 1,-1 };
        static constexpr std::array<PopIndex, 7> opp = { 0, 3, 4, 1, 2, 6, 5 };

        static_assert(detail::checkOpposite3D<Q>(cx, cy, cz, opp), "Error: opposite velocities do not match!");
        static_assert(detail::checkWeightsBounds<Q>(weights),      "Error: weights out of bounds!");
        static_assert(detail::checkWeightsSum<Q>(weights),         "Error: weights do not sum to 1.0!");
    };

} // namespace lbm::velocity