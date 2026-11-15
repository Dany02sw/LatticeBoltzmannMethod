#pragma once

#include <string_view>

#include <lbm/types.hpp>
#include <lbm/postprocess/norm/norm_kind.hpp>
#include <lbm/postprocess/norm/traits/norm_traits.hpp>
#include <lbm/postprocess/detail/concepts.hpp>
#include <lbm/grid/utils/grid_reduction.hpp>


namespace lbm::postprocess {

    namespace detail {
    
        template <NormKind NK>
        concept ReportableNorm = requires {
            NormTraits<NK>::name;
        };
    
    } // namespace detail
    

    template <NormKind NK, Dim D>
        requires detail::NormTraitsObj<NK>
    [[nodiscard]] Real gridNorm(const GridBuffer<Field<D>>& grid_field, Real cell_measure = Real(1)) noexcept {
        return NormTraits<NK>::finalize(grid::gridReduction<NormTraits<NK>>(grid_field), cell_measure);
    }


    template <NormKind NK>
        requires detail::ReportableNorm<NK>
    [[nodiscard]] constexpr std::string_view gridNormName() noexcept {
        return NormTraits<NK>::name;
    }

} // namespace lbm::postprocess