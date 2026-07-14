#pragma once

#include <velocity/velocity.hpp>
#include <grids/grids.hpp>
namespace lbm::bcs {
    
    template <velocity::VelocitySet VS>
    struct PeriodicBC{
        public:

            template <grid::Grid1D G>
            void apply(G& g, int x) const{
                for(int q = 0; q < VS::Q; ++q){
                    const int tx = oppositeTarget(x, VS::cx[q], g.nx());
                    g.f_new(x,q) = g.f(g.nodeIndex({tx}), q);
                }
            }
            
            template <grid::Grid2D G>
            void apply(G& g, int x, int y) const{
                const int node_idx = g.nodeIndex({x, y});
                for(int q = 0; q < VS::Q; ++q){
                    const int tx = oppositeTarget(x, VS::cx[q], g.nx());
                    const int ty = oppositeTarget(y, VS::cy[q], g.ny());
                    g.f_new(node_idx,q) = g.f(g.nodeIndex({tx, ty}), q);
                }
            }

            template <grid::Grid3D G>
            void apply(G& g, int x, int y, int z) const{
                const int node_idx = g.nodeIndex({x, y, z});
                for(int q = 0; q < VS::Q; ++q){
                    const int tx = oppositeTarget(x, VS::cx[q], g.nx());
                    const int ty = oppositeTarget(y, VS::cy[q], g.ny());
                    const int tz = oppositeTarget(z, VS::cz[q], g.nz());
                    g.f_new(node_idx,q) = g.f(g.nodeIndex({tx, ty, tz}), q);
                }
            }

        private:
            int oppositeTarget(int coord, int c_q, int size) const {
                return (coord + c_q + size)%size;
            }
            
    };
    
} // namespace lbm::bcs