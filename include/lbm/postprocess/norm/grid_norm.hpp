#pragma once

#include <string_view>
#include <utility>

#include <lbm/types.hpp>
#include <lbm/postprocess/norm/norm_kind.hpp>
#include <lbm/postprocess/norm/traits/norm_traits.hpp>
#include <lbm/postprocess/detail/concepts.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/grid/utils/grid_reduction.hpp>
#include <lbm/grid/utils/grid_index_range.hpp>


namespace lbm::postprocess {

    namespace detail {
    
        template <NormKind NK>
        concept ReportableNorm = requires {
            NormTraits<NK>::name;
        };
    
    } // namespace detail
    


    template <NormKind NK, typename V, grid::IndexRange R>
        requires detail::NormTraitsObj<NK>
    [[nodiscard]] Real gridNorm(const GridBuffer<V>& grid_field, R&& indices, Real cell_measure = Real(1)) noexcept {
        return NormTraits<NK>::finalize(grid::gridReduction<NormTraits<NK>>(grid_field, std::forward<R>(indices)), cell_measure);
    }

    template <NormKind NK, typename V>
        requires detail::NormTraitsObj<NK>
    [[nodiscard]] Real gridNorm(const GridBuffer<V>& grid_field, Real cell_measure = Real(1)) noexcept {
        return gridNorm<NK>(grid_field, grid::gridIndexRange(grid_field), cell_measure);
    }



    template <NormKind NK>
        requires detail::ReportableNorm<NK>
    [[nodiscard]] constexpr std::string_view gridNormName() noexcept {
        return NormTraits<NK>::name;
    }

} // namespace lbm::postprocess