#pragma once

#include <lbm/types.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/bcs/concepts.hpp>
#include <lbm/bcs/detail/bcs_input.hpp>

namespace lbm::bcs::detail {

    template <velocity::VelocitySet VS, grid::Layout<VS::D> L, FoldablePolicy<VS, L> Derived>
    struct FoldableBC {
        [[nodiscard]] Real operator()(NodeContext<VS, L> node_context, PopIndex q) const noexcept {
            const DistrIndices bc_target = Derived::target(node_context.topology, q);
            return node_context.populations.f(bc_target.idx, bc_target.q);
        }
    };

} // namespace lbm::bcs::detail