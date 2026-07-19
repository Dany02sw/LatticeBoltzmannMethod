#pragma once

#include <array>

#include <alias.hpp>
#include <velocity/detail/check.hpp>

namespace lbm::velocity{

/**
 * D3Q15 velocity set — 3D, 15 directions.
 * 
 * Index layout:
 *   q= 0                      : ( 0, 0, 0)  rest
 *   q= 1.. 6  cartesian axes  : (+x,-x,+y,-y,+z,-z)
 *   q= 7..10  corners  cz=+1  : CCW from (+1,+1,+1)
 *   q=11..14  corners  cz=-1  : CCW from (+1,+1,-1)
 */
struct [[deprecated("Use D3Q19 or D3Q27 instead")]] D3Q15 {
    static constexpr Dim         D   = 3;
    static constexpr LatticeSize Q   = 15;
    static constexpr Real        CS2 = 1.0/3.0;

    static constexpr std::array<Real, 15> weights = {
         2.0/9,                                       // rest
         1.0/9,  1.0/9,  1.0/9,  1.0/9, 1.0/9, 1.0/9, // cartesian
        1.0/72, 1.0/72, 1.0/72, 1.0/72,               // corners cz=+1
        1.0/72, 1.0/72, 1.0/72, 1.0/72                // corners
    };
    static constexpr std::array<DirComp, 15> cx  = { 
        0,                // rest
        1, 0,-1, 0, 0, 0, // cartesian
        1,-1,-1, 1,       // corners cz=+1
        1,-1,-1, 1        // corners cz=-1
    };
    static constexpr std::array<DirComp, 15> cy  = {
        0,                // rest
        0, 1, 0,-1, 0, 0, // cartesian
        1, 1,-1,-1,       // corners cz=+1
        1, 1,-1,-1        // corners cz=-1
    };
    static constexpr std::array<DirComp, 15> cz  = {
         0,                // rest
         0, 0, 0, 0, 1,-1, // cartesian
         1, 1, 1, 1,       // corners cz=+1
        -1,-1,-1,-1        // corners cz=-1
    };
    static constexpr std::array<PopIndex, 15> opp = {
         0,
         3, 4, 1, 2, 6, 5, // cartesian 
        13,14,11,12,       // corners cz=+1
         9,10, 7, 8        // corners cz=-1
    };

    static_assert(detail::checkOpposite3D<Q>(cx, cy, cz, opp), "Error: opposite velocities do not match!");
    static_assert(detail::checkWeightsBounds<Q>(weights),      "Error: weights out of bounds!");
    static_assert(detail::checkWeightsSum<Q>(weights),         "Error: weights do not sum to 1.0!");
};

} // namespace lbm::velocity
