#pragma once

#include <lbm/types.hpp>
#include <lbm/postprocess/detail/concepts.hpp>
#include <lbm/postprocess/norm/norm_kind.hpp>
#include <lbm/postprocess/norm/traits/norm_traits.hpp>
#include <lbm/postprocess/errors/errors.hpp>
#include <lbm/grid/utils/grid_reduction.hpp>


namespace lbm::postprocess {

    template <NormKind NK, typename V>
        requires detail::NormTraitsObj<NK>
    [[nodiscard]] Real gridError(
        const GridBuffer<V>& lhs, const GridBuffer<V>& rhs,
        Real cell_measure = Real(1)
    ) noexcept {
        return NormTraits<NK>::finalize(grid::gridReduction<NormTraits<NK>>(lhs, rhs), cell_measure);
    }


    template <typename V>
    [[nodiscard]] Errors gridErrors(
        const GridBuffer<V>& lhs, const GridBuffer<V>& rhs,
        Real cell_measure = Real(1)
    ) noexcept {
        return {
            .l1   = gridError<NormKind::L1>(lhs,   rhs, cell_measure),
            .l2   = gridError<NormKind::L2>(lhs,   rhs, cell_measure),
            .linf = gridError<NormKind::LInf>(lhs, rhs, cell_measure)
        };
    }


} // namespace lbm::postprocess