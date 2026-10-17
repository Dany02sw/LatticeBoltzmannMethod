#pragma once

#include <tbx/concepts/not_self.hpp>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/grid.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/linalg/operators/elementwise/sum.hpp>
#include <lbm/linalg/operators/elementwise/mod.hpp>
#include <lbm/bcs/concepts.hpp>
#include <lbm/bcs/detail/bcs_input.hpp>

namespace lbm::bcs {
    
    template <velocity::VelocitySet VS, grid::Layout<VS::D> L, BCPolicy<VS, L> Policy>
    class BCCore {
        public:
            template <typename... Args>
                requires tbx::concepts::NotSelf<BCCore, Args...>
            explicit BCCore(grid::Grid<VS, L>& grid, Args&&... args) noexcept :
                grid_{grid},
                policy_{std::forward<Args>(args)...} {}

                
            void apply(const Coords<VS::D>& coords) const noexcept {
                const Index node_idx = grid_.layout().nodeIndex(coords);
                const detail::NodeContext<VS, L> context{
                    .coords      = coords,
                    .node_idx    = node_idx,
                    .populations = grid_.populations(),
                    .layout      = grid_.layout()
                };
                for(PopIndex q = 0; q < VS::Q; ++q)
                    grid_.populations().f_new(node_idx, q) = policy_(context, q);
            }


        private:
            grid::Grid<VS, L>& grid_;
            const Policy policy_;

    };
    
} // namespace lbm::bcs