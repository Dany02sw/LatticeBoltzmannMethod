#pragma once

#include <concepts>

#include <lbm/types.hpp>
#include <lbm/grids/concepts.hpp>

namespace lbm::bcs {

    template <typename Policy, typename G>
    concept BCPolicy1D = 
        grid::Grid1D<G> && 
        requires(Policy& p, G& g, Coord x){
            { p.apply(g, x) } -> std::same_as<void>;
        };

    template <typename Policy, typename G>
    concept BCPolicy2D = 
        grid::Grid2D<G> && 
        requires(Policy& p, G& g, Coord x, Coord y){
            { p.apply(g, x, y) } -> std::same_as<void>;
        };


    template <typename Policy, typename G>
    concept BCPolicy3D = 
        grid::Grid3D<G> && 
        requires(Policy& p, G& g, Coord x, Coord y, Coord z){
            { p.apply(g, x, y, z) } -> std::same_as<void>;
        };

    
    template <typename Policy, typename G>
    concept BCPolicy = BCPolicy1D<Policy, G> || BCPolicy2D<Policy, G> || BCPolicy3D<Policy, G>;

} // namespace lbm::bcs