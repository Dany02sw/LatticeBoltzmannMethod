#pragma once

#include "../../grids/grids.hpp"

namespace lbm::bcs {
    
    template <lbm::grid::Grid3D G, typename Policy>
    void applyRight(G& g, const Policy& p){
        for(int j = 0; j < g.ny(); ++j)
            for(int k = 0; k < g.nz(); ++k)
                p.apply(g, g.nx()-1, j, k);
    }

    template <lbm::grid::Grid3D G, typename Policy>
    void applyTop(G& g, const Policy& p){
        for(int i = 0; i < g.nx(); ++i)
            for(int k = 0; k < g.nz(); ++k)
                p.apply(g, i, g.ny()-1, k);
    }

    template <lbm::grid::Grid3D G, typename Policy>
    void applyLeft(G& g, const Policy& p){
        for(int j = 0; j < g.ny(); ++j)
            for(int k = 0; k < g.nz(); ++k)
                p.apply(g, 0, j, k);
    }

    template <lbm::grid::Grid3D G, typename Policy>
    void applyBottom(G& g, const Policy& p){
        for(int i = 0; i < g.nx(); ++i)
            for(int k = 0; k < g.nz(); ++k)
                p.apply(g, i, 0, k);
    }

    template <lbm::grid::Grid3D G, typename Policy>
    void applyFront(G& g, const Policy& p){
        for(int i = 0; i < g.nx(); ++i)
            for(int j = 0; j < g.ny(); ++j)
                p.apply(g, i, j, g.nz()-1);
    }

    template <lbm::grid::Grid3D G, typename Policy>
    void applyBack(G& g, const Policy& p){
        for(int i = 0; i < g.nx(); ++i)
            for(int j = 0; j < g.ny(); ++j)
                p.apply(g, i, j, 0);
    }

} // namespace lbm::bcs