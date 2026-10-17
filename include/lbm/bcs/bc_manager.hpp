#pragma once

#include <vector>

#include <tbx/concepts/not_self.hpp>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/grid/utils/for_each_coord.hpp>
#include <lbm/grid/grid.hpp>
#include <lbm/bcs/concepts.hpp>
#include <lbm/bcs/bc_core.hpp>

namespace lbm::bcs {

    template <velocity::VelocitySet VS, grid::Layout<VS::D> L, BCPolicy<VS, L> Policy>
    class BCManager {
        public:
            template <typename MaskPredicate, typename... Args>
                requires tbx::concepts::NotSelf<BCManager, Args...>
            explicit BCManager(grid::Grid<VS, L>& grid, MaskPredicate&& mask_predicate, Args&&... args) :
                bc_core_{grid, std::forward<Args>(args)...},
                nodes_{buildNodesVector(grid, mask_predicate)} {}

            
            void apply() const noexcept {
                for (const Coords<VS::D>& node_coords : nodes_)
                    bc_core_.apply(node_coords);
            }

        private:
            BCCore<VS, L, Policy>      bc_core_;
            std::vector<Coords<VS::D>> nodes_;

            template <typename MaskPredicate>
            [[nodiscard]] static std::vector<Coords<VS::D>> buildNodesVector(
                const grid::Grid<VS, L>& grid,
                MaskPredicate&& mask_predicate
            ) {
                std::vector<Coords<VS::D>> nodes;
                grid::forEachCoord(
                    grid.layout().sizes(),
                    [&](const Coords<VS::D>& coords) {
                        if(mask_predicate(coords))
                            nodes.push_back(coords);
                    }
                );
                return nodes;
            }
    };

} // namespace lbm::bcs