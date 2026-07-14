#pragma once

#include <bcs/validation.hpp>

namespace lbm::bcs {
    
    template <typename G, BCPolicy2D<G> Policy>
    void applyRight(G& g, const Policy& p){
        for(int j = 0; j < g.ny(); ++j)
            p.apply(g, g.nx()-1, j);
    }

    template <typename G, BCPolicy2D<G> Policy>
    void applyTop(G& g, const Policy& p){
        for(int i = 0; i < g.nx(); ++i)
            p.apply(g, i, g.ny()-1);
    }

    template <typename G, BCPolicy2D<G> Policy>
    void applyLeft(G& g, const Policy& p){
        for(int j = 0; j < g.ny(); ++j)
            p.apply(g, 0, j);
    }

    template <typename G, BCPolicy2D<G> Policy>
    void applyBottom(G& g, const Policy& p){
        for(int i = 0; i < g.nx(); ++i)
            p.apply(g, i, 0);
    }

} // namespace lbm::bcs