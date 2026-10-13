#pragma once

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>

namespace lbm::bcs {
    
    template <velocity::VelocitySet VS>
    struct PeriodicBC {
        public:

            template <grid::Grid1D G>
            void apply(G& g, Coord x) const{
                for(PopIndex q = 0; q < VS::Q; ++q){
                    const Coord tx = oppositeTarget(x, VS::cx[q], g.nx());
                    g.f_new(x, q) = g.f(g.nodeIndex({tx}), q);
                }
            }
            
            template <grid::Grid2D G>
            void apply(G& g, Coord x, Coord y) const{
                const Index node_idx = g.nodeIndex({x, y});
                for(PopIndex q = 0; q < VS::Q; ++q){
                    const Coord tx = oppositeTarget(x, VS::cx[q], g.nx());
                    const Coord ty = oppositeTarget(y, VS::cy[q], g.ny());
                    g.f_new(node_idx, q) = g.f(g.nodeIndex({tx, ty}), q);
                }
            }

            template <grid::Grid3D G>
            void apply(G& g, Coord x, Coord y, Coord z) const{
                const Index node_idx = g.nodeIndex({x, y, z});
                for(PopIndex q = 0; q < VS::Q; ++q){
                    const Coord tx = oppositeTarget(x, VS::cx[q], g.nx());
                    const Coord ty = oppositeTarget(y, VS::cy[q], g.ny());
                    const Coord tz = oppositeTarget(z, VS::cz[q], g.nz());
                    g.f_new(node_idx, q) = g.f(g.nodeIndex({tx, ty, tz}), q);
                }
            }

        private:
            [[nodiscard]] Coord oppositeTarget(Coord coord, DirComp c_q, Coord size) const {
                return (coord + c_q + size)%size;
            }
            
    };
    
} // namespace lbm::bcs