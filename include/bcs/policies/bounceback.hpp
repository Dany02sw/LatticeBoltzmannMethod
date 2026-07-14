#pragma once

#include <velocity/velocity.hpp>
#include <grids/grids.hpp>

namespace lbm::bcs {
    
    template <velocity::VelocitySet VS>
    struct BouncebackBC{

        template <grid::Grid1D G>
        void apply(G& g, int x) const{
            for(int q = 0; q < VS::Q; ++q)
                g.f_new(x,q) = g.f(x,VS::opp[q]);
        }
        
        template <grid::Grid2D G>
        void apply(G& g, int x, int y) const{
            const int node_idx = g.nodeIndex({x, y});
            for(int q = 0; q < VS::Q; ++q)
                g.f_new(node_idx, q) = g.f(node_idx, VS::opp[q]);
        }
        
        template <grid::Grid3D G>
        void apply(G& g, int x, int y, int z) const{
            const int node_idx = g.nodeIndex({x, y, z});
            for(int q = 0; q < VS::Q; ++q)
                g.f_new(node_idx, q) = g.f(node_idx, VS::opp[q]);
        }
    };
    
} // namespace lbm::bcs