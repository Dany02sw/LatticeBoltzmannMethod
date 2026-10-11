#pragma once

#include <lbm/types.hpp>
#include <lbm/bcs/concepts.hpp>

namespace lbm::bcs {
    
    template <typename G, BCPolicy2D<G> Policy>
    void applyRight(G& g, const Policy& p){
        for(Coord y = 0; y < g.ny(); ++y)
            p.apply(g, g.nx()-1, y);
    }

    template <typename G, BCPolicy2D<G> Policy>
    void applyTop(G& g, const Policy& p){
        for(Coord x = 0; x < g.nx(); ++x)
            p.apply(g, x, g.ny()-1);
    }

    template <typename G, BCPolicy2D<G> Policy>
    void applyLeft(G& g, const Policy& p){
        for(Coord y = 0; y < g.ny(); ++y)
            p.apply(g, 0, y);
    }

    template <typename G, BCPolicy2D<G> Policy>
    void applyBottom(G& g, const Policy& p){
        for(Coord x = 0; x < g.nx(); ++x)
            p.apply(g, x, 0);
    }

} // namespace lbm::bcs