#pragma once

#include <array>

#include <lbm/types.hpp>
#include <lbm/velocity/detail/check.hpp>

namespace lbm::velocity {

    namespace detail {
    
        /**
         * Literal weights for D3Q27
         */
        struct D3Q27Weights {
            static constexpr Real rest      = Real(8)/27;
            static constexpr Real cartesian = Real(2)/27;
            static constexpr Real edge      = Real(1)/54;
            static constexpr Real corner    = Real(1)/216;
        };
    
    } // namespace detail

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

        using W = detail::D3Q27Weights;

        static constexpr Dim         D   = 3;
        static constexpr LatticeSize Q   = 27;
        static constexpr Real        CS2 = Real(1)/3;

        static constexpr std::array<Real, 27> weights = {
            W::rest,                                                // rest
            W::cartesian, W::cartesian, W::cartesian, W::cartesian, // cartesian +x,-x,+y,-y
            W::cartesian, W::cartesian,                             // cartesian +z,-z
            W::edge, W::edge, W::edge, W::edge,                     // xy plane edges
            W::edge, W::edge, W::edge, W::edge,                     // xz plane edges
            W::edge, W::edge, W::edge, W::edge,                     // yz plane edges
            W::corner, W::corner, W::corner, W::corner,             // corners
            W::corner, W::corner, W::corner, W::corner              // corners
        };

        static constexpr std::array<DirComp, 27> cx = {
            0,                // rest
            1, 0,-1, 0, 0, 0, // cartesian
            1,-1,-1, 1,       // xy plane edges
            1,-1,-1, 1,       // xz plane edges
            0, 0, 0, 0,       // yz plane edges
            1,-1,-1, 1,       // corners cz=+1
            1,-1,-1, 1        // corners cz=-1
        };
        static constexpr std::array<DirComp, 27> cy = {
            0,                // rest
            0, 1, 0,-1, 0, 0, // cartesian
            1, 1,-1,-1,       // xy plane edges
            0, 0, 0, 0,       // zx plane edges
            1,-1,-1, 1,       // yz plane edges
            1, 1,-1,-1,       // corners cz=+1
            1, 1,-1,-1        // corners cz=-1
        };
        static constexpr std::array<DirComp, 27> cz = {
            0,                // rest
            0, 0, 0, 0, 1,-1, // cartesian
            0, 0, 0, 0,       // xy plane edges
            1, 1,-1,-1,       // xz plane edges
            1, 1,-1,-1,       // yz plane edges
            1, 1, 1, 1,       // corners cz=+1
            -1,-1,-1,-1       // corners cz=-1
        };
        static constexpr std::array<PopIndex, 27> opp = {
            0,
            3, 4, 1, 2, 6, 5, // cartesian 
            9,10, 7, 8,       // xy plane edges
            13,14,11,12,      // xz plane edges
            17,18,15,16,      // yz plane edges
            25,26,23,24,      // corners cz=+1 -> cz=-1
            21,22,19,20       // corners cz=-1 -> cz=+1
        };

        static_assert(detail::checkOpposite3D<Q>(cx, cy, cz, opp), "Error: opposite velocities do not match!");
        static_assert(detail::checkWeightsBounds<Q>(weights),      "Error: weights out of bounds!");
        static_assert(detail::checkWeightsSum<Q>(weights),         "Error: weights do not sum to 1.0!");
    };

} // namespace lbm::velocity