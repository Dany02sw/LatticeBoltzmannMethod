#pragma once

#include <string_view>

#include <lbm/types.hpp>
#include <lbm/grid/postprocess/norm_kind.hpp>
#include <lbm/grid/postprocess/norm_traits/norm_traits.hpp>
#include <lbm/grid/postprocess/detail/concepts.hpp>
#include <lbm/grid/utils/grid_reduction.hpp>

namespace lbm::grid {

    template <NormKind NK, Dim D>
        requires detail::NormTraitsObj<NK>
    [[nodiscard]] Real gridNorm(const GridBuffer<Field<D>>& grid_field, Real weight = Real(1)) noexcept {
        return NormTraits<NK>::finalize(gridReduce<NormTraits<NK>>(grid_field), weight);
    }


    template <NormKind NK>
        requires detail::ReportableNorm<NK>
    [[nodiscard]] constexpr std::string_view gridNormName() noexcept {
        return NormTraits<NK>::name;
    }

} // namespace lbm::grid