#pragma once

#include <concepts>
#include <optional>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/grid/detail/topology_context.hpp>
#include <lbm/bcs/detail/bcs_input.hpp>
#include <lbm/bcs/detail/solid_boundary_tag.hpp>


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
        typename M::PolicyType;
        { M::D      }          -> std::convertible_to<Dim>;
        { m.apply() } noexcept -> std::same_as<void>;
        { m.nodes() } noexcept -> std::same_as<const std::vector<Coords<M::D>>&>;
    };


    template <typename BCSet, Dim D>
    concept BoundaryConditionSet = requires(const BCSet& d) {
        { d.applyBoundaryConditions() } noexcept -> std::same_as<void>;
        { d.solidNodes()              }          -> std::same_as<std::vector<Coords<D>>>;
    };

    
    template <typename Policy>
    concept SolidBC = std::derived_from<Policy, detail::SolidBoundaryTag>;


    template <typename M, Dim D>
    concept MaskPredicate = requires(M m, const Coords<D>& coords) {
        { m(coords) } -> std::same_as<bool>;
    };


    template <typename Derived, typename VS, typename L>
    concept FoldablePolicy =
        velocity::VelocitySet<VS> &&
        grid::Layout<L, VS::D>    &&
        requires(detail::TopologyContext<VS, L> topology, PopIndex q) {
            { Derived::target(topology, q) } noexcept -> std::same_as<detail::DistrIndices>;
        };


    template <typename F, typename VS, typename L>
    concept FoldEntryLike = 
        velocity::VelocitySet<VS> &&
        grid::Layout<L, VS::D>    &&
        requires (const F& f) {
            typename F::PolicyType;
            requires FoldablePolicy<typename F::PolicyType, VS, L>;
            requires MaskPredicate<decltype(f.owns), VS::D>;
        };


    template <typename BR, typename VS, typename L>
    concept BoundaryResolver = 
        velocity::VelocitySet<VS> &&
        grid::Layout<L, VS::D>    &&
        requires (const BR& br, grid::detail::TopologyContext<VS, L> topology, PopIndex q, const Coords<VS::D>& raw_target) {
            { br.resolve(topology, q, raw_target) } noexcept -> std::same_as<std::optional<grid::detail::DistrIndices>>;
        };

} // namespace lbm::bcs