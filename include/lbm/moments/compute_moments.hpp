#pragma once

#include <lbm/types.hpp>
#include <lbm/moments/macro_state.hpp>
#include <lbm/linalg/operators/elementwise/sum_in_place.hpp>
#include <lbm/linalg/operators/elementwise/product.hpp>
#include <lbm/linalg/operators/elementwise/product_in_place.hpp>
#include <lbm/grid/fields/populations_buffer.hpp>
#include <lbm/velocity/concepts.hpp>


namespace lbm::moments {

    template <velocity::VelocitySet VS>
    [[nodiscard]] MacroState<VS::D> computeMoments(const grid::PopulationsBuffer<VS::Q>& populations, Index idx) noexcept {
        using linalg::operator+=;
        using linalg::operator*;
        using linalg::operator*=;
        
        Real rho = 0;
        Field<VS::D> u{};

        for (PopIndex q = 0; q < VS::Q; ++q) {
            const Direction<VS::D>& c_q = VS::directions[q];
            const Real              f_q = populations.f(idx, q);

            rho += f_q;
            u   += f_q * c_q;
        }
        Real one_over_rho = Real(1) / rho;
        u *= one_over_rho;

        return {
            .rho          = rho,
            .one_over_rho = one_over_rho,
            .u            = u
        };
    }

} // namespace lbm::moments