#pragma once

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/grid.hpp>
#include <lbm/grid/layout/concepts.hpp>
#include <lbm/linalg/operators/elementwise/sum.hpp>
#include <lbm/linalg/operators/elementwise/mod.hpp>

namespace lbm::bcs {
    
    template <velocity::VelocitySet VS, grid::Layout<VS::D> L>
    class PeriodicBC {
        public:
            explicit PeriodicBC(grid::Grid<VS, L>& grid) noexcept :
                grid_{grid} {}
                
            void apply(const Coords<VS::D>& coords) const noexcept {
                const Index node_idx = grid_.layout().nodeIndex(coords);
                for(PopIndex q = 0; q < VS::Q; ++q){
                    const Coords<VS::D> target     = oppositeTarget(coords, VS::directions[q], grid_.layout().sizes());
                    const Index         target_idx = grid_.layout().nodeIndex(target);
                    grid_.populations().f_new(node_idx, q) = grid_.populations().f(target_idx, q);
                }
            }

        private:
            grid::Grid<VS, L>& grid_;
            
            [[nodiscard]] Coord oppositeTarget(
                const Coords<VS::D>& coords,
                const Direction<VS::D>& c_q,
                const Coords<VS::D>& sizes
            ) const {
                using linalg::operator+;
                return (coords + c_q + sizes) % sizes;
            }
            
    };
    
} // namespace lbm::bcs