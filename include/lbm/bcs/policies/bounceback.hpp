#pragma once

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/grid/topology_context.hpp>
#include <lbm/grid/distr_indices.hpp>
#include <lbm/bcs/detail/solid_boundary_tag.hpp>
#include <lbm/bcs/detail/foldable_dynamic_bc.hpp>


namespace lbm::bcs {
    
    template <velocity::VelocitySet VS, grid::Layout<VS::D> L>
    struct BouncebackBC :
        public detail::SolidBoundaryTag,
        public detail::FoldableDynamicBC<VS, L, BouncebackBC<VS, L>> {

        [[nodiscard]] static constexpr grid::DistrIndices sourceIndices(
            grid::TopologyContext<VS, L> topology_context,
            PopIndex q
        ) noexcept {
            return {
                .idx = topology_context.node_idx,
                .q   = VS::opp[q]
            };
        }
    };
    
} // namespace lbm::bcs