#pragma once

#include <array>

#include <velocity/detail/check_opposite.hpp>

namespace lbm::velocity{

    /**
     * D1Q3 velocity set — 1D, 3 directions.
     * 
     * Index layout:
     * 2 0 1
     *
     */
    struct D1Q3 {
        static constexpr int D = 1;
        static constexpr int Q = 3;
        static constexpr double CS2 = 1.0/3.0;
        
        static constexpr std::array<double, 3> weights = {
            2.0/3,
            1.0/6, 1.0/6
        };
        static constexpr std::array<int, 3> cx  = { 0, 1,-1 }; // represents a direction
        static constexpr std::array<int, 3> opp = { 0, 2, 1 }; // represents an index

        static_assert(detail::checkOpposite1D<Q>(cx, opp), "Error: opposite velocities do not match!");
    };

} // namespace lbm::velocity
