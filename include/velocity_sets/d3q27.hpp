#pragma once
//! TO CHECK
#include <array>

namespace lbm::velocity {

/**
 * D3Q27 velocity set — 3D, 27 directions.
 * Full cube stencil. Better rotational invariance than D3Q19.
 * Recommended for compressible flows or high-accuracy simulations.
 *
 * Index layout:
 *   0        — rest
 *   1– 6     — face neighbors (±x, ±y, ±z)
 *   7–18     — edge neighbors (±x±y, ±x±z, ±y±z)
 *   19–26    — corner neighbors (±x±y±z)
 */
struct D3Q27 {
    static constexpr int D = 3;
    static constexpr int Q = 27;

    static constexpr std::array<double, 27> weights = {
        8.0/27,                                         // rest
        2.0/27, 2.0/27, 2.0/27, 2.0/27, 2.0/27, 2.0/27, // faces
        1.0/54, 1.0/54, 1.0/54, 1.0/54,                // edges ±x±y
        1.0/54, 1.0/54, 1.0/54, 1.0/54,                // edges ±x±z
        1.0/54, 1.0/54, 1.0/54, 1.0/54,                // edges ±y±z
        1.0/216, 1.0/216, 1.0/216, 1.0/216,            // corners
        1.0/216, 1.0/216, 1.0/216, 1.0/216
    };

    static constexpr std::array<int, 27> cx = {
         0,                         // rest
         1, -1,  0,  0,  0,  0,    // faces
         1, -1,  1, -1,             // edges ±x±y
         1, -1,  1, -1,             // edges ±x±z
         0,  0,  0,  0,             // edges ±y±z
         1, -1,  1, -1,             // corners
         1, -1,  1, -1
    };
    static constexpr std::array<int, 27> cy = {
         0,                         // rest
         0,  0,  1, -1,  0,  0,    // faces
         1,  1, -1, -1,             // edges ±x±y
         0,  0,  0,  0,             // edges ±x±z
         1,  1, -1, -1,             // edges ±y±z
         1,  1, -1, -1,             // corners
         1,  1, -1, -1
    };
    static constexpr std::array<int, 27> cz = {
         0,                         // rest
         0,  0,  0,  0,  1, -1,    // faces
         0,  0,  0,  0,             // edges ±x±y
         1,  1, -1, -1,             // edges ±x±z
         1,  1, -1, -1,             // edges ±y±z
         1,  1,  1,  1,             // corners
        -1, -1, -1, -1
    };
    static constexpr std::array<int, 27> opp = {
         0,                         // rest
         2,  1,  4,  3,  6,  5,    // faces
         9,  8, 11, 10,             // edges ±x±y
        13, 12, 15, 14,             // edges ±x±z
        17, 16, 19, 18,             // edges ±y±z
        23, 22, 21, 20,             // corners
        27, 26, 25, 24              // BUG: placeholder — verify manually
    };

    static_assert(
        [](){
            for(int q = 1; q < Q; ++q)
                if((cx[opp[q]] != -cx[q]) || (cy[opp[q]] != -cy[q]) || (cz[opp[q]] != -cz[q]))
                    return false;
            return true;
        }(),
        "Error: opposite velocities do not match!"
    );
};

} /*lbm::velocity*/