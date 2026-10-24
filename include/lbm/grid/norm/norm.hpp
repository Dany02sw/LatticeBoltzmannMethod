#pragma once

#include <string_view>
#include <limits>

#include <lbm/types.hpp>
#include <lbm/grid/norm/norm_kind.hpp>
#include <lbm/grid/norm/traits/norm_traits.hpp>
#include <lbm/grid/utils/grid_reduction.hpp>

#include <tbx/io/print.hpp>

namespace lbm::grid {

    namespace detail {
    
        template <NormKind NK>
        concept ReportableNorm = requires {
            NormTraits<NK>::name;
        };

        template <NormKind NK>
        concept NormTraitsObj = requires (Real x, Real w) {
            { NormTraits<NK>::finalize(x, w) } -> std::convertible_to<Real>;
        };
    
    } // namespace detail


    struct Errors {
        Real l1   = std::numeric_limits<Real>::quiet_NaN();
        Real l2   = std::numeric_limits<Real>::quiet_NaN();
        Real linf = std::numeric_limits<Real>::quiet_NaN();

        void printErrors() {
            tbx::io::print("||err||_L1   =",   l1);
            tbx::io::print("||err||_L2   =",   l2);
            tbx::io::print("||err||_LInf =", linf);
        }
    };


    template <NormKind NK, Dim D>
        requires detail::NormTraitsObj<NK>
    [[nodiscard]] Real gridNorm(const GridBuffer<Field<D>>& grid_field, Real weight = Real(1)) noexcept {
        return NormTraits<NK>::finalize(gridReduce<NormTraits<NK>>(grid_field), weight);
    }


    template <NormKind NK, Dim D>
        requires detail::NormTraitsObj<NK>
    [[nodiscard]] Real gridError(
        const GridBuffer<Field<D>>& grid_field_new,
        const GridBuffer<Field<D>>& grid_field_old,
        Real weight = Real(1)
    ) noexcept {
        return NormTraits<NK>::finalize(gridReduce<NormTraits<NK>>(grid_field_new, grid_field_old), weight);
    }


    template <Dim D>
    [[nodiscard]] Errors gridErrors(
        const GridBuffer<Field<D>>& grid_field_new,
        const GridBuffer<Field<D>>& grid_field_old,
        Real weight = Real(1)
    ) noexcept {
        return {
            .l1   = gridError<NormKind::L1>(grid_field_new, grid_field_old, weight),
            .l2   = gridError<NormKind::L2>(grid_field_new, grid_field_old, weight),
            .linf = gridError<NormKind::LInf>(grid_field_new, grid_field_old, weight)
        };
    }


    template <NormKind NK>
        requires detail::ReportableNorm<NK>
    [[nodiscard]] constexpr std::string_view gridNormName() noexcept {
        return NormTraits<NK>::name;
    }

} // namespace lbm::grid