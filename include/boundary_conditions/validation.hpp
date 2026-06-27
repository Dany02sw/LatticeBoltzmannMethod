#pragma once

#include <concepts>

#include "../grids/grids.hpp"
namespace lbm::boundaryconditions {
    
    template <typename H, typename G>
    concept BCHandler1D = 
        lbm::grid::Grid1D<G> &&
        requires(const H& h, G& g, int x){
            { h.apply(g,x) } -> std::same_as<void>;
        };

    template <typename H, typename G>
    concept BCHandler2D = 
        lbm::grid::Grid2D<G> &&
        requires(const H& h, G& g, int x, int y){
            { h.apply(g,x,y) } -> std::same_as<void>;
        };

    template <typename H, typename G>
    concept BCHandler3D = lbm::grid::Grid3D<G> &&
    requires(const H& h, G& g, int x, int y, int z){
        { h.apply(g,x,y,z) } -> std::same_as<void>;
    };

    template <typename H, typename G>
    concept BCHandler = BCHandler1D<H, G> || BCHandler2D<H, G> || BCHandler3D<H, G>;

} /* lbm::boundaryconditions */