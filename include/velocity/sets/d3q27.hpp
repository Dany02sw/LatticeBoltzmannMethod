#pragma once

#include <array>

#include <velocity/detail/check_opposite.hpp>

namespace lbm::velocity {

/**
 * D3Q27 velocity set — 3D, 27 directions.
 * Full cube stencil. Better rotational invariance than D3Q19.
 * Recommended for compressible flows or high-accuracy simulations.
 *
 * Index layout:
 *   q= 0                      : ( 0, 0, 0)  rest
 *   q= 1.. 6  cartesian axes  : (+x,-x,+y,-y,+z,-z)
 *   q= 7..10  xy-plane edges  : CCW from (+1,+1, 0)
 *   q=11..14  xz-plane edges  : CCW from (+1, 0,+1)
 *   q=15..18  yz-plane edges  : CCW from ( 0,+1,+1)
 *   q=19..22  corners  cz=+1  : CCW from (+1,+1,+1)
 *   q=23..26  corners  cz=-1  : CCW from (+1,+1,-1)
 */
struct D3Q27 {
    static constexpr int D = 3;
    static constexpr int Q = 27;
    static constexpr double CS2 = 1.0/3.0;

    static constexpr std::array<double, 27> weights = {
         8.0/27,                                            // rest
         2.0/27,  2.0/27,  2.0/27,  2.0/27, 2.0/27, 2.0/27, // cartesian
         1.0/54,  1.0/54,  1.0/54,  1.0/54,                 // xy plane edges
         1.0/54,  1.0/54,  1.0/54,  1.0/54,                 // xz plane edges
         1.0/54,  1.0/54,  1.0/54,  1.0/54,                 // yz plane edges
        1.0/216, 1.0/216, 1.0/216, 1.0/216,                 // corners
        1.0/216, 1.0/216, 1.0/216, 1.0/216                  // corners
    };

    static constexpr std::array<int, 27> cx = {
        0,                // rest
        1, 0,-1, 0, 0, 0, // cartesian
        1,-1,-1, 1,       // xy plane edges
        1,-1,-1, 1,       // xz plane edges
        0, 0, 0, 0,       // yz plane edges
        1,-1,-1, 1,       // corners cz=+1
        1,-1,-1, 1        // corners cz=-1
    };
    static constexpr std::array<int, 27> cy = {
        0,                // rest
        0, 1, 0,-1, 0, 0, // cartesian
        1, 1,-1,-1,       // xy plane edges
        0, 0, 0, 0,       // zx plane edges
        1,-1,-1, 1,       // yz plane edges
        1, 1,-1,-1,       // corners cz=+1
        1, 1,-1,-1        // corners cz=-1
    };
    static constexpr std::array<int, 27> cz = {
         0,                // rest
         0, 0, 0, 0, 1,-1, // cartesian
         0, 0, 0, 0,       // xy plane edges
         1, 1,-1,-1,       // xz plane edges
         1, 1,-1,-1,       // yz plane edges
         1, 1, 1, 1,       // corners cz=+1
        -1,-1,-1,-1        // corners cz=-1
    };
    static constexpr std::array<int, 27> opp = {
         0,
         3, 4, 1, 2, 6, 5, // cartesian 
         9,10, 7, 8,       // xy plane edges
        13,14,11,12,       // xz plane edges
        17,18,15,16,       // yz plane edges
        25,26,23,24,       // corners cz=+1 -> cz=-1
        21,22,19,20        // corners cz=-1 -> cz=+1
    };

    static_assert(detail::checkOpposite3D<Q>(cx, cy, cz, opp), "Error: opposite velocities do not match!");
};

} // namespace lbm::velocity