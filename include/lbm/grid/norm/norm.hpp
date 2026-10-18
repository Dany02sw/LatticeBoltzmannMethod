#pragma once

#include <string_view>

#include <lbm/types.hpp>
#include <lbm/grid/norm/norm_kind.hpp>
#include <lbm/grid/norm/traits/norm_traits.hpp>
#include <lbm/grid/utils/grid_reduction.hpp>

namespace lbm::grid {

    namespace detail {
    
        template <NormKind NK>
        concept ReportableNorm = requires {
            NormTraits<NK>::name;
        };
    
    } // namespace detail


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


    template <NormKind NK>
        requires detail::ReportableNorm<NK>
    [[nodiscard]] constexpr std::string_view gridNormName() noexcept {
        return NormTraits<NK>::name;
    }

} // namespace lbm::grid