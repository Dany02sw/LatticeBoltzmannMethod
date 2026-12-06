#pragma once

#include <utility>

#include <lbm/types.hpp>
#include <lbm/postprocess/detail/concepts.hpp>
#include <lbm/postprocess/norm/norm_kind.hpp>
#include <lbm/postprocess/norm/traits/norm_traits.hpp>
#include <lbm/postprocess/errors/errors.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/grid/utils/grid_reduction.hpp>
#include <lbm/grid/utils/grid_index_range.hpp>

namespace lbm::postprocess {

    template <NormKind NK, typename V, grid::IndexRange R>
        requires detail::NormTraitsObj<NK>
    [[nodiscard]] Real gridError(
        const GridBuffer<V>& lhs, const GridBuffer<V>& rhs, R&& indices,
        Real cell_measure = Real(1)
    ) noexcept {
        return NormTraits<NK>::finalize(grid::gridReduction<NormTraits<NK>>(lhs, rhs, std::forward<R>(indices)), cell_measure);
    }

    template <NormKind NK, typename V>
        requires detail::NormTraitsObj<NK>
    [[nodiscard]] Real gridError(
        const GridBuffer<V>& lhs, const GridBuffer<V>& rhs,
        Real cell_measure = Real(1)
    ) noexcept {
        return gridError<NK>(lhs, rhs, grid::gridIndexRange(lhs), cell_measure);
    }



    template <typename V, grid::IndexRange R>
    [[nodiscard]] Errors gridErrors(
        const GridBuffer<V>& lhs, const GridBuffer<V>& rhs, R&& indices,
        Real cell_measure = Real(1)
    ) noexcept {
        return {
            .l1   = gridError<NormKind::L1>(lhs, rhs, indices, cell_measure),
            .l2   = gridError<NormKind::L2>(lhs, rhs, indices, cell_measure),
            .linf = gridError<NormKind::LInf>(lhs, rhs, indices, cell_measure)
        };
    }

    template <typename V>
    [[nodiscard]] Errors gridErrors(
        const GridBuffer<V>& lhs, const GridBuffer<V>& rhs,
        Real cell_measure = Real(1)
    ) noexcept {
        return gridErrors(lhs, rhs, grid::gridIndexRange(lhs), cell_measure);
    }


} // namespace lbm::postprocess