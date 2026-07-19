#pragma once

#include <array>

#include <alias.hpp>
#include <velocity/detail/check.hpp>

namespace lbm::velocity{

/**
 * D3Q19 velocity set — 3D, 19 directions.
 * 
 * Index layout:
 *   q= 0                      : ( 0, 0, 0)  rest
 *   q= 1.. 6  cartesian axes  : (+x,-x,+y,-y,+z,-z)
 *   q= 7..10  xy-plane edges  : CCW from (+1,+1, 0)
 *   q=11..14  xz-plane edges  : CCW from (+1, 0,+1)
 *   q=15..18  yz-plane edges  : CCW from ( 0,+1,+1)
 */
struct D3Q19 {
    static constexpr Dim         D   = 3;
    static constexpr LatticeSize Q   = 19;
    static constexpr Real        CS2 = 1.0/3.0;

    static constexpr std::array<Real, 19> weights = {
         1.0/3,                                         // rest
        1.0/18, 1.0/18, 1.0/18, 1.0/18, 1.0/18, 1.0/18, // cartesian
        1.0/36, 1.0/36, 1.0/36, 1.0/36,                 // xy plane edges
        1.0/36, 1.0/36, 1.0/36, 1.0/36,                 // xz plane edges
        1.0/36, 1.0/36, 1.0/36, 1.0/36                  // yz plane edges
    };
    static constexpr std::array<DirComp, 19> cx  = { 
        0,                // rest
        1, 0,-1, 0, 0, 0, // cartesian
        1,-1,-1, 1,       // xy plane edges
        1,-1,-1, 1,       // xz plane edges
        0, 0, 0, 0        // yz plane edges
    };
    static constexpr std::array<DirComp, 19> cy  = {
        0,                // rest
        0, 1, 0,-1, 0, 0, // cartesian
        1, 1,-1,-1,       // xy plane edges
        0, 0, 0, 0,       // zx plane edges
        1,-1,-1, 1        // yz plane edges
    };
    static constexpr std::array<DirComp, 19> cz  = {
        0,                // rest
        0, 0, 0, 0, 1,-1, // cartesian
        0, 0, 0, 0,       // xy plane edges
        1, 1,-1,-1,       // xz plane edges
        1, 1,-1,-1        // yz plane edges
    };
    static constexpr std::array<PopIndex, 19> opp = {
         0,
         3, 4, 1, 2, 6, 5, // cartesian 
         9,10, 7, 8,       // xy plane edges
        13,14,11,12,       // xz plane edges
        17,18,15,16        // yz plane edges
    };

    static_assert(detail::checkOpposite3D<Q>(cx, cy, cz, opp), "Error: opposite velocities do not match!");
    static_assert(detail::checkWeightsBounds<Q>(weights),      "Error: weights out of bounds!");
    static_assert(detail::checkWeightsSum<Q>(weights),         "Error: weights do not sum to 1.0!");
};

} // namespace lbm::velocity
