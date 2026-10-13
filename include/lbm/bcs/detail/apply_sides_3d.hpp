#pragma once

#include <lbm/types.hpp>
#include <lbm/bcs/concepts.hpp>

namespace lbm::bcs {
    
    template <typename G, BCPolicy3D<G> Policy>
    void applyRight(G& g, const Policy& p){
        for(Coord y = 0; y < g.ny(); ++y)
            for(Coord z = 0; z < g.nz(); ++z)
                p.apply(g, g.nx()-1, y, z);
    }

    template <typename G, BCPolicy3D<G> Policy>
    void applyTop(G& g, const Policy& p){
        for(Coord x = 0; x < g.nx(); ++x)
            for(Coord z = 0; z < g.nz(); ++z)
                p.apply(g, x, g.ny()-1, z);
    }

    template <typename G, BCPolicy3D<G> Policy>
    void applyLeft(G& g, const Policy& p){
        for(Coord y = 0; y < g.ny(); ++y)
            for(Coord z = 0; z < g.nz(); ++z)
                p.apply(g, 0, y, z);
    }

    template <typename G, BCPolicy3D<G> Policy>
    void applyBottom(G& g, const Policy& p){
        for(Coord x = 0; x < g.nx(); ++x)
            for(Coord z = 0; z < g.nz(); ++z)
                p.apply(g, x, 0, z);
    }

    template <typename G, BCPolicy3D<G> Policy>
    void applyFront(G& g, const Policy& p){
        for(Coord x = 0; x < g.nx(); ++x)
            for(Coord y = 0; y < g.ny(); ++y)
                p.apply(g, x, y, g.nz()-1);
    }

    template <typename G, BCPolicy3D<G> Policy>
    void applyBack(G& g, const Policy& p){
        for(Coord x = 0; x < g.nx(); ++x)
            for(Coord y = 0; y < g.ny(); ++y)
                p.apply(g, x, y, 0);
    }

} // namespace lbm::bcs