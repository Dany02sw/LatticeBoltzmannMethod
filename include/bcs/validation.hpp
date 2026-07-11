#pragma once

#include <concepts>

#include <grids/validation.hpp>
namespace lbm::bcs {

    template <typename Policy, typename G>
    concept BCPolicy1D = 
        grid::Grid1D<G> && 
        requires(Policy& p, G& g, int x){
            { p.apply(g, x) }       -> std::same_as<void>;
        };

    template <typename Policy, typename G>
    concept BCPolicy2D = 
        grid::Grid2D<G> && 
        requires(Policy& p, G& g, int x, int y){
            { p.apply(g, x, y) } -> std::same_as<void>;
        };


    template <typename Policy, typename G>
    concept BCPolicy3D = 
        grid::Grid3D<G> && 
        requires(Policy& p, G& g, int x, int y, int z){
            { p.apply(g, x, y, z) } -> std::same_as<void>;
        };

    
    template <typename Policy, typename G>
    concept BCPolicy = BCPolicy1D<Policy, G> || BCPolicy2D<Policy, G> || BCPolicy3D<Policy, G>;

} // namespace lbm::bcs