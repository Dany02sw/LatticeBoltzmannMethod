#pragma once

#include "../../velocity_sets/velocity_sets.hpp"
#include "../../grids/grids.hpp"
namespace lbm::boundaryconditions {
    
    template <lbm::velocity::VelocitySet VS>
    struct BouncebackHandler{

        template <lbm::grid::Grid1D G>
        void apply(G& g, int x) const{
            for(int q = 0; q < VS::Q; ++q)
                g.f_new(x,q) = g.f(x,VS::opp[q]);
        }
        
        template <lbm::grid::Grid2D G>
        void apply(G& g, int x, int y) const{
            for(int q = 0; q < VS::Q; ++q)
                g.f_new(x,y,q) = g.f(x,y,VS::opp[q]);
        }
        
        template <lbm::grid::Grid3D G>
        void apply(G& g, int x, int y, int z) const{
            for(int q = 0; q < VS::Q; ++q)
                g.f_new(x,y,z,q) = g.f(x,y,z,VS::opp[q]);
        }
    };
    
} /* lbm::boundaryconditions */