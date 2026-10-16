#pragma once

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/layout/concepts.hpp>
#include <lbm/grid/grid.hpp>

namespace lbm::bcs {
    
    template <velocity::VelocitySet VS, grid::Layout<VS::D> L>
    class BouncebackBC {
        public:
            explicit BouncebackBC(grid::Grid<VS, L>& grid) noexcept :
                grid_{grid} {}

            void apply(const Coords<VS::D>& coords) const noexcept {
                const Index node_idx = grid_.layout().nodeIndex(coords);
                for(PopIndex q = 0; q < VS::Q; ++q)
                    grid_.populations().f_new(node_idx, q) = grid_.populations().f(node_idx, VS::opp[q]);
            }

        private:
            grid::Grid<VS, L>& grid_;
    };
    
} // namespace lbm::bcs