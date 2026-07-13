#pragma once

#include <array>

#include <velocity/detail/check_opposite.hpp>

namespace lbm::velocity {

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
        static constexpr int D = 3;
        static constexpr int Q = 7;
        static constexpr double CS2 = 1.0/3.0;

        static constexpr std::array<double, 7> weights = {
            1.0/4,
            1.0/8, 1.0/8, 1.0/8, 1.0/8,
            1.0/8, 1.0/8
        };
        static constexpr std::array<int, 7> cx  = { 0, 1, 0,-1, 0, 0, 0 };
        static constexpr std::array<int, 7> cy  = { 0, 0, 1, 0,-1, 0, 0 };
        static constexpr std::array<int, 7> cz  = { 0, 0, 0, 0, 0, 1,-1 };
        static constexpr std::array<int, 7> opp = { 0, 3, 4, 1, 2, 6, 5 };

        static_assert(detail::checkOpposite3D<Q>(cx, cy, cz, opp), "Error: opposite velocities do not match!");
    };

} // namespace lbm::velocity