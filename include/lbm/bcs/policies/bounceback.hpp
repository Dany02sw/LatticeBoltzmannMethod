#pragma once

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>

namespace lbm::bcs {
    
    template <velocity::VelocitySet VS>
    struct BouncebackBC{

        template <grid::Grid1D G>
        void apply(G& g, Coord x) const{
            for(PopIndex q = 0; q < VS::Q; ++q)
                g.f_new(x, q) = g.f(x, VS::opp[q]);
        }
        
        template <grid::Grid2D G>
        void apply(G& g, Coord x, Coord y) const{
            const Index node_idx = g.nodeIndex({x, y});
            for(PopIndex q = 0; q < VS::Q; ++q)
                g.f_new(node_idx, q) = g.f(node_idx, VS::opp[q]);
        }
        
        template <grid::Grid3D G>
        void apply(G& g, Coord x, Coord y, Coord z) const{
            const Index node_idx = g.nodeIndex({x, y, z});
            for(PopIndex q = 0; q < VS::Q; ++q)
                g.f_new(node_idx, q) = g.f(node_idx, VS::opp[q]);
        }
    };
    
} // namespace lbm::bcs