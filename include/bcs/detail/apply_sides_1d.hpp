#pragma once

#include <grids/grids.hpp>

namespace lbm::bcs {
    
    template <lbm::grid::Grid1D G, typename Policy>
    void applyRight(G& g, const Policy& p){
        p.apply(g, g.nx()-1);
    }

    template <lbm::grid::Grid1D G, typename Policy>
    void applyLeft(G& g, const Policy& p){
        p.apply(g, 0);
    }

} // namespace lbm::bcs