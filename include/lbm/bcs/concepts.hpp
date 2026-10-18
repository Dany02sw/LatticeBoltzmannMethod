#pragma once

#include <concepts>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/bcs/detail/bcs_input.hpp>

namespace lbm::bcs {

    template <typename P, typename VS, typename L>
    concept BCPolicy = 
        velocity::VelocitySet<VS> &&
        grid::Layout<L, VS::D>    &&
        requires(const P p, detail::NodeContext<VS, L> node_context, PopIndex q) {
            { p(node_context, q) } -> std::same_as<Real>;
        };


    template <typename M>
    concept BCManagerLike = requires(const M& m) {
        { m.apply() } noexcept -> std::same_as<void>;
    };


    template <typename D>
    concept BoundaryConditionSet = requires(const D& d) {
        { d.applyBoundaryConditions() } noexcept -> std::same_as<void>;
    };
    

} // namespace lbm::bcs