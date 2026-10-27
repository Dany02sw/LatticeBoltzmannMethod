#pragma once

#include <concepts>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/grid/topology_context.hpp>
#include <lbm/grid/distr_indices.hpp>
#include <lbm/bcs/detail/node_context.hpp>
#include <lbm/bcs/detail/solid_boundary_tag.hpp>
#include <lbm/bcs/detail/wall_link.hpp>


namespace lbm::bcs::detail {

    template <typename P, typename VS, typename L>
    concept DynamicBCPolicy = 
        velocity::VelocitySet<VS> &&
        grid::Layout<L, VS::D>    &&
        requires(const P p, detail::NodeContext<VS, L> node_context, PopIndex q) {
            { p(node_context, q) } -> std::same_as<Real>;
        };

    // inutile, da togliere
    template <typename P, typename VS, typename L>
    concept WallBCPolicy = 
        velocity::VelocitySet<VS> &&
        grid::Layout<L, VS::D>    &&
        requires(const P p, const grid::PopulationsBuffer<VS::Q>& populations, const detail::WallLink<VS::D>& link) {
            { p(populations, link) } -> std::same_as<Real>;
        };

    

    template <typename M>
    concept BCManagerLike = requires(const M& m) {
        typename M::PolicyType;
        { M::D      }          -> std::convertible_to<Dim>;
        { m.apply() } noexcept -> std::same_as<void>;
    } && (
        requires(const M& m) {
            { m.nodes() } noexcept -> std::same_as<const std::vector<Coords<M::D>>&>;
        } || 
        requires(const M& m) {
            { m.nodes() } -> std::same_as<std::vector<Coords<M::D>>>;
        }
    );

    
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
        requires(grid::TopologyContext<VS, L> topology, PopIndex q, const Coords<VS::D>& raw_target) {
            { Derived::targetIndices(topology, q, raw_target) } noexcept -> std::same_as<grid::DistrIndices>;
        };


    template <typename F, typename VS, typename L>
    concept EntryLike = 
        velocity::VelocitySet<VS> &&
        grid::Layout<L, VS::D>    &&
        requires (const F& f) {
            typename F::PolicyType;
            requires MaskPredicate<decltype(f.owns), VS::D>;
        };


    template <typename F, typename VS, typename L>
    concept FoldEntryLike = 
        EntryLike<F, VS, L> &&
        requires (const F& f) {
            requires FoldablePolicy<typename F::PolicyType, VS, L>;
        };
    

} // namespace lbm::bcs::detail