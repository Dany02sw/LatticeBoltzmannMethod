#pragma once

#include <lbm/bcs/concepts.hpp>

namespace lbm::bcs {
    
    template <typename G, BCPolicy1D<G> Policy>
    void applyRight(G& g, const Policy& p){
        p.apply(g, g.nx()-1);
    }

    template <typename G, BCPolicy1D<G> Policy>
    void applyLeft(G& g, const Policy& p){
        p.apply(g, 0);
    }

} // namespace lbm::bcs