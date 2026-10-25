#pragma once

#include <concepts>

#include <lbm/types.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/grid/distr_indices.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/bcs/detail/node_context.hpp>

namespace lbm::bcs::detail {

    template <typename Derived, typename VS, typename L>
    concept FoldableDynamicPolicy =
        velocity::VelocitySet<VS> &&
        grid::Layout<L, VS::D>    &&
        requires(grid::TopologyContext<VS, L> topology, PopIndex q) {
            { Derived::sourceIndices(topology, q) } noexcept -> std::same_as<grid::DistrIndices>;
        };


    template <velocity::VelocitySet VS, grid::Layout<VS::D> L, typename Derived>
    struct FoldableDynamicBC {
        [[nodiscard]] Real operator()(NodeContext<VS, L> node_context, PopIndex q) const noexcept {
            static_assert(FoldableDynamicPolicy<Derived, VS, L>, "Derived does not satisfy FoldableDynamicPolicy concept!");
            const grid::DistrIndices bc_target = Derived::sourceIndices(node_context.topology, q);
            return node_context.populations.f(bc_target.idx, bc_target.q);
        }
    };

} // namespace lbm::bcs::detail