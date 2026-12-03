#pragma once

#include <concepts>
#include <type_traits>
#include <span>
#include <utility>

#include <tbx/linalg/operators/elementwise/sum_in_place.hpp>
#include <tbx/linalg/operators/elementwise/subtraction.hpp>
#include <tbx/linalg/operators/elementwise/subtraction_in_place.hpp>
#include <tbx/linalg/operators/elementwise/product.hpp>
#include <tbx/linalg/operators/inner.hpp>

#include <lbm/types.hpp>
#include <lbm/forcing/concepts.hpp>
#include <lbm/velocity/hermite_constants.hpp>
#include <lbm/velocity/concepts.hpp>


namespace lbm::forcing {

    namespace detail {
    
        template <typename F, typename VS>
        concept ForceField = 
            velocity::VelocitySet<VS> &&
            requires(const F& f, Index idx) {
                { f(idx) } noexcept -> std::convertible_to<Field<VS::D>>;
            };
    
    } // namespace detail


    using tbx::linalg::operator*;
    
    template <velocity::VelocitySet VS, detail::ForceField<VS> F>
    class GuoForcing {
        public:
            explicit GuoForcing(F force) noexcept(std::is_nothrow_move_constructible_v<F>) :
                force_{std::move(force)} {}



            [[nodiscard]] Field<VS::D> evalForceAtIndex(Index idx) const noexcept {
                return force_(idx);
            }


            static constexpr void correctVelocity(
                Field<VS::D>& u,
                Real one_over_rho_ref,
                const Field<VS::D>& f_idx
            ) noexcept {
                using tbx::linalg::operator+=;
                const Real one_over_2rho = Real(0.5) * one_over_rho_ref;
                u += one_over_2rho * f_idx;
            }


            [[nodiscard]] static constexpr Real computeSourceTerm(
                const Field<VS::D>& u, Real cu_over_cs2,
                PopIndex q, const Field<VS::D>& f_idx
            ) noexcept {
                using tbx::linalg::operator-=;
                const Real one_plus_cu_inv_cs2 = Real(1) + cu_over_cs2;
                Field<VS::D> c_scaled_minus_u = one_plus_cu_inv_cs2 * VS::c[q];
                c_scaled_minus_u -= u;
                const Real source_term = w_over_cs2_[q] * tbx::linalg::inner(
                    c_scaled_minus_u,
                    f_idx
                );

                return source_term;
            }


            [[nodiscard]] static constexpr Real computeSourceTerm0(
                const Field<VS::D>& u, const Field<VS::D>& f_idx
            ) noexcept {
                constexpr Real minus_w0_over_cs2 = - w_over_cs2_[0];
                return minus_w0_over_cs2 * tbx::linalg::inner(u, f_idx);
            }

        private:
            using HC = velocity::HermiteConstants<VS>;
            const F force_;
            static constexpr WeightsSet<VS::Q> w_over_cs2_{
                std::span<const Real, VS::Q>(VS::w.data(), VS::Q) * HC::one_over_cs2
            };

    };


    template <velocity::VelocitySet VS, detail::ForceField<VS> F>
    [[nodiscard]] constexpr auto makeGuoForcing(F force) noexcept(std::is_nothrow_move_constructible_v<F>) {
        return GuoForcing<VS, F>{std::move(force)};
    }

    
    template <velocity::VelocitySet VS>
    struct GuoForcingFactory {
        template <detail::ForceField<VS> F>
        [[nodiscard]] constexpr auto operator()(F force) const noexcept(std::is_nothrow_move_constructible_v<F>) {
            return makeGuoForcing<VS>(std::move(force));
        }
    };

} // namespace lbm::forcing