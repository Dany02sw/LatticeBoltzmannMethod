#pragma once

#include <bcs/validation.hpp>

namespace lbm::bcs {
    
    template <typename G, BCPolicy3D<G> Policy>
    void applyRight(G& g, const Policy& p){
        for(int j = 0; j < g.ny(); ++j)
            for(int k = 0; k < g.nz(); ++k)
                p.apply(g, g.nx()-1, j, k);
    }

    template <typename G, BCPolicy3D<G> Policy>
    void applyTop(G& g, const Policy& p){
        for(int i = 0; i < g.nx(); ++i)
            for(int k = 0; k < g.nz(); ++k)
                p.apply(g, i, g.ny()-1, k);
    }

    template <typename G, BCPolicy3D<G> Policy>
    void applyLeft(G& g, const Policy& p){
        for(int j = 0; j < g.ny(); ++j)
            for(int k = 0; k < g.nz(); ++k)
                p.apply(g, 0, j, k);
    }

    template <typename G, BCPolicy3D<G> Policy>
    void applyBottom(G& g, const Policy& p){
        for(int i = 0; i < g.nx(); ++i)
            for(int k = 0; k < g.nz(); ++k)
                p.apply(g, i, 0, k);
    }

    template <typename G, BCPolicy3D<G> Policy>
    void applyFront(G& g, const Policy& p){
        for(int i = 0; i < g.nx(); ++i)
            for(int j = 0; j < g.ny(); ++j)
                p.apply(g, i, j, g.nz()-1);
    }

    template <typename G, BCPolicy3D<G> Policy>
    void applyBack(G& g, const Policy& p){
        for(int i = 0; i < g.nx(); ++i)
            for(int j = 0; j < g.ny(); ++j)
                p.apply(g, i, j, 0);
    }

} // namespace lbm::bcs