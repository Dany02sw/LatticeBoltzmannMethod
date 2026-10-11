#pragma once

#include <array>

#include <lbm/types.hpp>
#include <lbm/velocity/detail/check.hpp>

namespace lbm::velocity{

    namespace detail {
    
        /**
         * Literal weights for D3Q15
         */
        struct D3Q15Weights {
            static constexpr Real rest      = Real(2)/9;
            static constexpr Real cartesian = Real(1)/9;
            static constexpr Real corner    = Real(1)/72;
        };
    
    } // namespace detail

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

        using W = detail::D3Q15Weights;

        static constexpr Dim         D   = 3;
        static constexpr LatticeSize Q   = 15;
        static constexpr Real        CS2 = Real(1)/3;

        static constexpr std::array<Real, 15> weights = {
            W::rest,                                                // rest
            W::cartesian, W::cartesian, W::cartesian, W::cartesian, // cartesian +x,-x,+y,-y
            W::cartesian, W::cartesian,                             // cartesian +z, -z
            W::corner,    W::corner,    W::corner,    W::corner,    // corners cz=+1
            W::corner,    W::corner,    W::corner,    W::corner     // corners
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
            -1,-1,-1,-1       // corners cz=-1
        };
        static constexpr std::array<PopIndex, 15> opp = {
            0,
            3, 4, 1, 2, 6, 5, // cartesian 
            13,14,11,12,      // corners cz=+1
            9,10, 7, 8        // corners cz=-1
        };

        static_assert(detail::checkOpposite3D<Q>(cx, cy, cz, opp), "Error: opposite velocities do not match!");
        static_assert(detail::checkWeightsBounds<Q>(weights),      "Error: weights out of bounds!");
        static_assert(detail::checkWeightsSum<Q>(weights),         "Error: weights do not sum to 1.0!");
};

} // namespace lbm::velocity
