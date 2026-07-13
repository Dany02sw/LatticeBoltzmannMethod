#pragma once

#include <array>

#include <velocity/detail/check_opposite.hpp>

namespace lbm::velocity {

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
        static constexpr int D = 2;
        static constexpr int Q = 5;
        static constexpr double CS2 = 1.0/3.0;
        
        static constexpr std::array<double, 5> weights = {
            1.0/3,
            1.0/6, 1.0/6, 1.0/6, 1.0/6
        };
        static constexpr std::array<int, 5> cx  = { 0, 1, 0,-1, 0 };
        static constexpr std::array<int, 5> cy  = { 0, 0, 1, 0,-1 };
        static constexpr std::array<int, 5> opp = { 0, 3, 4, 1, 2 };

        static_assert(detail::checkOpposite2D<Q>(cx, cy, opp), "Error: opposite velocities do not match!");
    };

} // namespace lbm::velocity