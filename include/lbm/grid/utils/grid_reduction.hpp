#pragma once

#include <concepts>

#include <lbm/types.hpp>
#include <lbm/linalg/operators/detail/concepts.hpp>

namespace lbm::grid {

    namespace detail {
    
        template <typename T, Dim D>
        concept GridReductionTraits = requires(const Field<D>& a, const Field<D>& b, Real x) {
            typename T::GridReductionOp;
            { T::nodalContribution(a)    } noexcept -> std::convertible_to<Real>;
            { T::nodalContribution(a, b) } noexcept -> std::convertible_to<Real>;
            { T::finalize(x)             }          -> std::convertible_to<Real>;
        } &&
        linalg::detail::ReductionOperator<typename T::GridReductionOp, Real>;
    
    } // namespace detail


    
    template <typename Traits, Dim D>
        requires detail::GridReductionTraits<Traits, D>
    [[nodiscard]] Real gridReduce(const GridBuffer<Field<D>>& grid_field) noexcept {
        Real accumulator = Traits::GridReductionOp::template identity<Real>();
        for (const auto& nodal_field : grid_field)
            accumulator = Traits::GridReductionOp::apply(accumulator, Traits::nodalContribution(nodal_field));
        return Traits::finalize(accumulator);
    }


    template <typename Traits, Dim D>
        requires detail::GridReductionTraits<Traits, D>
    [[nodiscard]] Real gridReduce(
        const GridBuffer<Field<D>>& grid_field_new,
        const GridBuffer<Field<D>>& grid_field_old
    ) noexcept {
        Real accumulator = Traits::GridReductionOp::template identity<Real>();
        for (Index i = 0; i < Index(grid_field_new.size()); ++i)
            accumulator = Traits::GridReductionOp::apply(
                accumulator,
                Traits::nodalContribution(grid_field_new[i], grid_field_old[i])
            );
        return Traits::finalize(accumulator);
    }

} // namespace lbm::grid