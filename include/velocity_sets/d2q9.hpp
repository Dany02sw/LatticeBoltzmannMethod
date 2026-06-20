#pragma once

#include <array>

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

    static constexpr std::array<double, 9> weights = {
        4.0/9,
        1.0/9,  1.0/9,  1.0/9,  1.0/9,
        1.0/36, 1.0/36, 1.0/36, 1.0/36
    };

    static constexpr std::array<int, 9> cx  = { 0, 1, 0,-1, 0, 1,-1,-1, 1 };
    static constexpr std::array<int, 9> cy  = { 0, 0, 1, 0,-1, 1, 1,-1,-1 };
    static constexpr std::array<int, 9> opp = { 0, 3, 4, 1, 2, 7, 8, 5, 6 };

    // Asserts
    static_assert(
        [](){
            for(int q = 1; q < Q; ++q)
                if((cx[opp[q]] != -cx[q]) || (cy[opp[q]] != -cy[q]))
                    return false;
            return true;
        },
        "Error: opposite velocities do not match!"
    );
};

} /*lbm::velocity*/
