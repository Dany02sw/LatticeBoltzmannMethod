#pragma once

#include <limits>
#include <cstddef>
#include <cassert>

#include <lbm/types.hpp>
#include <lbm/grid/postprocess/norm_kind.hpp>
#include <lbm/grid/postprocess/norm_traits/norm_traits.hpp>
#include <lbm/grid/postprocess/detail/concepts.hpp>
#include <lbm/grid/utils/grid_reduction.hpp>

#include <tbx/io/print.hpp>

namespace lbm::grid {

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


    template <std::size_t Nref>
    struct ErrorSeries {

        std::array<Real, Nref> l1;
        std::array<Real, Nref> l2;
        std::array<Real, Nref> linf;

        ErrorSeries() noexcept {
            l1.fill(std::numeric_limits<Real>::quiet_NaN());
            l2.fill(std::numeric_limits<Real>::quiet_NaN());
            linf.fill(std::numeric_limits<Real>::quiet_NaN());
        }

        void record(std::size_t ref_idx, Errors errors) noexcept {
            assert(ref_idx < Nref && "Index out of bounds!");
            l1[ref_idx]   = errors.l1;
            l2[ref_idx]   = errors.l2;
            linf[ref_idx] = errors.linf;
        }
        
    };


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

} // namespace lbm::grid