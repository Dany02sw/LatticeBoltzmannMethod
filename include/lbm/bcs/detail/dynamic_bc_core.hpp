#pragma once

#include <tbx/concepts/not_self.hpp>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>

#include <lbm/grid/grid.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/grid/topology_context.hpp>

#include <lbm/bcs/detail/concepts.hpp>
#include <lbm/bcs/detail/node_context.hpp>


namespace lbm::bcs::detail {
    
    template <velocity::VelocitySet VS, grid::Layout<VS::D> L, DynamicBCPolicy<VS, L> Policy>
    class DynamicBCCore {
        public:
            template <tbx::concepts::NotSelf<DynamicBCCore>... Args>
            explicit DynamicBCCore(grid::Grid<VS, L>& grid, Args&&... args) noexcept :
                grid_{grid},
                policy_{std::forward<Args>(args)...} {}

                
            void apply(const Coords<VS::D>& coords) const noexcept {
                const Index node_idx = grid_.layout().nodeIndex(coords);
                const grid::TopologyContext<VS, L> topology{
                    .coords   = coords,
                    .node_idx = node_idx,
                    .layout   = grid_.layout()
                };
                const detail::NodeContext<VS, L> context{
                    .topology    = topology,
                    .populations = grid_.populations()
                };
                for(PopIndex q = 0; q < VS::Q; ++q)
                    grid_.populations().f_new(node_idx, q) = policy_(context, q);
            }


        private:
            grid::Grid<VS, L>& grid_;
            const Policy policy_;

    };
    
} // namespace lbm::bcs::detail