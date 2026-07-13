#pragma once

#include <array>

#include <velocity/detail/check_opposite.hpp>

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
        static constexpr int D = 2;
        static constexpr int Q = 9;
        static constexpr double CS2 = 1.0/3.0;

        static constexpr std::array<double, 9> weights = {
            4.0/9,
            1.0/9,  1.0/9,  1.0/9,  1.0/9,
            1.0/36, 1.0/36, 1.0/36, 1.0/36
        };

        static constexpr std::array<int, 9> cx  = { 0, 1, 0,-1, 0, 1,-1,-1, 1 };
        static constexpr std::array<int, 9> cy  = { 0, 0, 1, 0,-1, 1, 1,-1,-1 };
        static constexpr std::array<int, 9> opp = { 0, 3, 4, 1, 2, 7, 8, 5, 6 };

        static_assert(detail::checkOpposite2D<Q>(cx, cy, opp), "Error: opposite velocities do not match!");
    };

} // namespace lbm::velocity
