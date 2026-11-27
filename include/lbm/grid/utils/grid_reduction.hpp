#pragma once

#include <concepts>
#include <tbx/linalg/operators/concepts.hpp>
#include <lbm/types.hpp>


namespace lbm::grid {

    namespace detail {
    
        template <typename T, typename V>
        concept GridReductionTraits = requires(const V& a, const V& b) {
            typename T::GridReductionOp;
            { T::nodalContribution(a)    } noexcept -> std::convertible_to<Real>;
            { T::nodalContribution(a, b) } noexcept -> std::convertible_to<Real>;
        } &&
        tbx::linalg::ReductionOperator<typename T::GridReductionOp, Real>;
    
    } // namespace detail


    
    template <typename Traits, typename V>
        requires detail::GridReductionTraits<Traits, V>
    [[nodiscard]] Real gridReduction(const GridBuffer<V>& grid_field) noexcept {
        Real accumulator = Traits::GridReductionOp::template identity<Real>();
        for (const auto& nodal_field : grid_field)
            accumulator = Traits::GridReductionOp::apply(accumulator, Traits::nodalContribution(nodal_field));
        return accumulator;
    }


    template <typename Traits, typename V>
        requires detail::GridReductionTraits<Traits, V>
    [[nodiscard]] Real gridReduction(
        const GridBuffer<V>& lhs,
        const GridBuffer<V>& rhs
    ) noexcept {
        Real accumulator = Traits::GridReductionOp::template identity<Real>();
        for (Index i = 0; i < Index(lhs.size()); ++i)
            accumulator = Traits::GridReductionOp::apply(
                accumulator,
                Traits::nodalContribution(lhs[i], rhs[i])
            );
        return accumulator;
    }

} // namespace lbm::grid