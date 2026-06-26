#pragma once

#include "../../velocity_sets/velocity_sets.hpp"
#include "../../grids/grids.hpp"
namespace lbm::boundaryconditions {
    
    template <lbm::velocity::VelocitySet VS>
    struct PeriodicHandler{

        template <lbm::grid::Grid1D G>
        void apply(G& g, int x) const{
            for(int q = 0; q < VS::Q; ++q)
                g.f_new(x,q) = g.f((x + VS::cx[q] + g.nx())%g.nx(), q);
        }
        
        template <lbm::grid::Grid2D G>
        void apply(G& g, int x, int y) const{
            for(int q = 0; q < VS::Q; ++q){
                g.f_new(x,y,q) = g.f(
                    (x + VS::cx[q] + g.nx())%g.nx(),
                    (y + VS::cy[q] + g.ny())%g.ny(),
                    q
                );
            }
        }

        template <lbm::grid::Grid3D G>
        void apply(G& g, int x, int y, int z) const{
            for(int q = 0; q < VS::Q; ++q){
                g.f_new(x,y,z,q) = g.f(
                    (x + VS::cx[q] + g.nx())%g.nx(),
                    (y + VS::cy[q] + g.ny())%g.ny(),
                    (z + VS::cz[q] + g.nz())%g.nz(),
                    q
                );
            }
        }
            
    };
    
} /* lbm::boundaryconditions */