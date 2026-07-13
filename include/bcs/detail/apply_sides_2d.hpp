#pragma once

#include <grids/grids.hpp>

namespace lbm::bcs {
    
    template <lbm::grid::Grid2D G, typename Policy>
    void applyRight(G& g, const Policy& p){
        for(int j = 0; j < g.ny(); ++j)
            p.apply(g, g.nx()-1, j);
    }

    template <lbm::grid::Grid2D G, typename Policy>
    void applyTop(G& g, const Policy& p){
        for(int i = 0; i < g.nx(); ++i)
            p.apply(g, i, g.ny()-1);
    }

    template <lbm::grid::Grid2D G, typename Policy>
    void applyLeft(G& g, const Policy& p){
        for(int j = 0; j < g.ny(); ++j)
            p.apply(g, 0, j);
    }

    template <lbm::grid::Grid2D G, typename Policy>
    void applyBottom(G& g, const Policy& p){
        for(int i = 0; i < g.nx(); ++i)
            p.apply(g, i, 0);
    }

} // namespace lbm::bcs