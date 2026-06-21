#pragma once
// ! TO CHECK
#include <array>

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

    static constexpr std::array<double, 5> weights = {
        1.0/3,
        1.0/6, 1.0/6, 1.0/6, 1.0/6
    };
    static constexpr std::array<int, 5> cx  = {  0, 1,  0, -1,  0 };
    static constexpr std::array<int, 5> cy  = {  0, 0,  1,  0, -1 };
    static constexpr std::array<int, 5> opp = {  0, 3,  4,  1,  2 };

    static_assert(
        [](){
            for(int q = 1; q < Q; ++q)
                if((cx[opp[q]] != -cx[q]) || (cy[opp[q]] != -cy[q]))
                    return false;
            return true;
        }(),
        "Error: opposite velocities do not match!"
    );
};

} /*lbm::velocity*/