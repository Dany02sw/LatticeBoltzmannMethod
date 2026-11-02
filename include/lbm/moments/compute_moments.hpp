#pragma once

#include <span>

#include <lbm/types.hpp>
#include <lbm/moments/macro_state.hpp>
#include <lbm/linalg/operators/elementwise/sum_in_place.hpp>
#include <lbm/linalg/operators/elementwise/product.hpp>
#include <lbm/linalg/operators/elementwise/product_in_place.hpp>
#include <lbm/velocity/concepts.hpp>


namespace lbm::moments {

    template <velocity::VelocitySet VS>
    [[nodiscard]] MacroState<VS::D> computeMoments(const std::span<const Real, VS::Q> f) noexcept {
        using linalg::operator+=;
        using linalg::operator*;
        using linalg::operator*=;
        
        Real rho       = f[0] + f[1];
        Field<VS::D> u = f[1] * VS::c[1];

        for (PopIndex q = 2; q < VS::Q; ++q) {
            const Real f_q = f[q];
            rho += f_q;
            u   += f_q * VS::c[q];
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