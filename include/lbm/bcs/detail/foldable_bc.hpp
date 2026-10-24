#pragma once

#include <concepts>

#include <lbm/types.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/bcs/detail/bcs_input.hpp>

namespace lbm::bcs::detail {

    template <typename Derived, typename VS, typename L>
    concept FoldablePolicy =
        velocity::VelocitySet<VS> &&
        grid::Layout<L, VS::D>    &&
        requires(TopologyContext<VS, L> topology, PopIndex q) {
            { Derived::target(topology, q) } noexcept -> std::same_as<BCTarget>;
        };


    template <velocity::VelocitySet VS, grid::Layout<VS::D> L, FoldablePolicy<VS, L> Derived>
    struct FoldableBC {
        [[nodiscard]] Real operator()(NodeContext<VS, L> node_context, PopIndex q) const noexcept {
            const BCTarget bc_target = Derived::target(node_context.topology, q);
            return node_context.populations.f(bc_target.idx, bc_target.q);
        }
    };

} // namespace lbm::bcs::detail