#pragma once

#include <lbm/types.hpp>
#include <lbm/grid/norm/norm_kind.hpp>
#include <lbm/grid/norm/traits/norm_traits.hpp>
#include <lbm/grid/utils/grid_reduction.hpp>

namespace lbm::grid {

    template <NormKind NK, Dim D>
    [[nodiscard]] Real gridNorm(const GridBuffer<Field<D>>& grid_field) noexcept {
        return gridReduce<NormTraits<NK>>(grid_field);
    }


    template <NormKind NK, Dim D>
    [[nodiscard]] Real gridError(
        const GridBuffer<Field<D>>& grid_field_new,
        const GridBuffer<Field<D>>& grid_field_old
    ) noexcept {
        return gridReduce<NormTraits<NK>>(grid_field_new, grid_field_old);
    }

} // namespace lbm::grid