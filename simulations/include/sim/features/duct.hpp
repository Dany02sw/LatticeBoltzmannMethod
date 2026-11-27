#pragma once

#include <cstddef>
#include <numbers>
#include <cmath>
#include <array>

#include <lbm/types.hpp>
#include <tbx/math/pow.hpp>


namespace sim::features {

    namespace detail {

        [[nodiscard]] inline lbm::Real onePlusExp(lbm::Real x) noexcept {
            return lbm::Real(1) + std::exp(x);
        }
    
    } // namespace detail


    struct DuctSeriesTerm {
        lbm::Real coeff;
        lbm::Real freq;
        lbm::Real two_freq;
        lbm::Real c_freq;
        lbm::Real inv_denom;
    };


    template <std::size_t NTerms>
    [[nodiscard]] std::array<DuctSeriesTerm, NTerms> ductSeriesTerms(lbm::Real b, lbm::Real c) noexcept {
        constexpr lbm::Real pi     = std::numbers::pi_v<lbm::Real>;
        const lbm::Real pi_inv_b   = pi / b;
        const lbm::Real pi_inv_2b  = lbm::Real(0.5) * pi_inv_b;
        const lbm::Real c_pi_inv_b = c * pi_inv_b;

        std::array<DuctSeriesTerm, NTerms> terms;
        for (std::size_t n_idx = 0; n_idx < NTerms; ++n_idx) {
            const std::size_t n    = 2 * n_idx + 1;
            const lbm::Real sign   = (n_idx % 2 == 0) ? lbm::Real(1) : lbm::Real(-1);
            const lbm::Real real_n = lbm::Real(n);

            const lbm::Real coeff    = sign * tbx::math::pow<3>(lbm::Real(1) / real_n);
            const lbm::Real freq     = real_n * pi_inv_2b;
            const lbm::Real two_freq = lbm::Real(2) * freq;
            const lbm::Real c_freq   = c * freq;
            const lbm::Real denom    = detail::onePlusExp(-c_pi_inv_b * real_n);

            terms[n_idx] = DuctSeriesTerm{
                .coeff = coeff, .freq = freq, .two_freq = two_freq, .c_freq = c_freq, .inv_denom = lbm::Real(1) / denom
            };
        }
        return terms;
    }


    template <std::size_t NTerms>
    [[nodiscard]] lbm::Real evaluateDuctSeries(const std::array<DuctSeriesTerm, NTerms>& terms, lbm::Real y, lbm::Real z) noexcept {
        const lbm::Real z_abs = std::abs(z);
        lbm::Real sum = lbm::Real(0);
        for (const auto& term : terms) {
            const lbm::Real cosh_ratio = term.inv_denom * detail::onePlusExp(-term.two_freq * z_abs) * std::exp(term.freq * z_abs - term.c_freq);
            sum += term.coeff * (lbm::Real(1) - cosh_ratio) * std::cos(term.freq * y);
        }
        return sum;
    }


    template <std::size_t NTerms>
    [[nodiscard]] lbm::Real ductCenterLineSum(const std::array<DuctSeriesTerm, NTerms>& terms) noexcept {
        return evaluateDuctSeries(terms, lbm::Real(0), lbm::Real(0));
    }


    template <std::size_t NTerms>
    [[nodiscard]] lbm::Real ductCenterLineSum(lbm::Real b, lbm::Real c) noexcept {
        const auto series_terms = ductSeriesTerms<NTerms>(b, c);
        return ductCenterLineSum(series_terms);
    }


    template <std::size_t NTerms>
    [[nodiscard]] lbm::Real ductExactPrefactor(
        const std::array<DuctSeriesTerm, NTerms>& terms, lbm::Real max_u
    ) noexcept {
        return max_u / ductCenterLineSum<NTerms>(terms);
    }


    template <std::size_t NTerms>
    [[nodiscard]] lbm::Real ductExactPrefactor(
        lbm::Real b, lbm::Real c, lbm::Real max_u
    ) noexcept {
        return max_u / ductCenterLineSum<NTerms>(b, c);
    }


    template <std::size_t NTerms>
    [[nodiscard]] lbm::Real ductBodyForce(
        lbm::Real nu, lbm::Real rho_0, lbm::Real b, lbm::Real c, lbm::Real max_u
    ) noexcept {
        constexpr lbm::Real pi3 = tbx::math::pow<3>(std::numbers::pi_v<lbm::Real>);
        return pi3 * nu * rho_0 * ductExactPrefactor<NTerms>(b, c, max_u) / (lbm::Real(16) * b * b);
    }

} // namespace sim::features