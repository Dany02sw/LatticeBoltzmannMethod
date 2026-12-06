#pragma once

#include <concepts>

#include <tbx/linalg/operators/concepts.hpp>

#include <lbm/types.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/grid/utils/grid_index_range.hpp>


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



    template <typename Traits, typename V, IndexRange R>
        requires detail::GridReductionTraits<Traits, V>
    [[nodiscard]] Real gridReduction(const GridBuffer<V>& grid_field, R&& indices) noexcept {
        Real accumulator = Traits::GridReductionOp::template identity<Real>();
        for (Index idx : indices)
            accumulator = Traits::GridReductionOp::apply(accumulator, Traits::nodalContribution(grid_field[idx]));
        return accumulator;
    }

    template <typename Traits, typename V>
        requires detail::GridReductionTraits<Traits, V>
    [[nodiscard]] Real gridReduction(const GridBuffer<V>& grid_field) noexcept {
        return gridReduction<Traits>(grid_field, gridIndexRange(grid_field));
    }

    

    template <typename Traits, typename V, IndexRange R>
        requires detail::GridReductionTraits<Traits, V>
    [[nodiscard]] Real gridReduction(
        const GridBuffer<V>& lhs, const GridBuffer<V>& rhs, R&& indices
    ) noexcept {
        Real accumulator = Traits::GridReductionOp::template identity<Real>();
        for (Index idx : indices)
            accumulator = Traits::GridReductionOp::apply(
                accumulator, Traits::nodalContribution(lhs[idx], rhs[idx])
            );
        return accumulator;
    }

    template <typename Traits, typename V>
        requires detail::GridReductionTraits<Traits, V>
    [[nodiscard]] Real gridReduction(
        const GridBuffer<V>& lhs, const GridBuffer<V>& rhs
    ) noexcept {
        return gridReduction<Traits>(lhs, rhs, gridIndexRange(lhs));
    }

} // namespace lbm::grid