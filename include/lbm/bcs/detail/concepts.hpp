#pragma once

#include <concepts>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>

#include <lbm/grid/concepts.hpp>
#include <lbm/grid/topology_context.hpp>
#include <lbm/grid/distr_indices.hpp>


namespace lbm::bcs::detail {

    template <typename BC>
    concept DynamicBC = requires(const BC& bc) {
        { BC::D      }          -> std::convertible_to<Dim>;
        { bc.apply() } noexcept -> std::same_as<void>;
    };


    template <typename Derived, typename VS, typename L>
    concept StaticBC =
        velocity::VelocitySet<VS> &&
        grid::Layout<L, VS::D>    &&
        requires(grid::TopologyContext<VS, L> topology, PopIndex q, const Coords<VS::D>& raw_target) {
            { Derived::targetIndices(topology, q, raw_target) } noexcept -> std::same_as<grid::DistrIndices>;
        };


    template <typename M, Dim D>
    concept MaskPredicate = requires(M m, const Coords<D>& coords) {
        { m(coords) } -> std::same_as<bool>;
    };

} // namespace lbm::bcs::detail