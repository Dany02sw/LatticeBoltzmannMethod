#pragma once

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/layout/concepts.hpp>
#include <lbm/bcs/detail/bcs_input.hpp>

namespace lbm::bcs {
    
    template <velocity::VelocitySet VS, grid::Layout<VS::D> L>
    struct BouncebackBC {
        [[nodiscard]] Real operator()(detail::NodeContext<VS, L> node_context, PopIndex q) const noexcept {
            return node_context.populations.f(node_context.node_idx, VS::opp[q]);
        }
    };
    
} // namespace lbm::bcs