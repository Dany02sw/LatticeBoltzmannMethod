#pragma once

#include <concepts>
#include <type_traits>

#include <lbm/types.hpp>
#include <lbm/linalg/operators/elementwise/sum.hpp>
#include <lbm/linalg/operators/elementwise/sum_in_place.hpp>
#include <lbm/linalg/operators/elementwise/subtraction.hpp>
#include <lbm/linalg/operators/elementwise/product.hpp>
#include <lbm/linalg/operators/inner.hpp>
#include <lbm/forcing/concepts.hpp>
#include <lbm/velocity/hermite_constants.hpp>
#include <lbm/velocity/concepts.hpp>

namespace lbm::forcing {

    namespace detail {
    
        template <typename F, typename VS>
        concept ForceField = 
            velocity::VelocitySet<VS> &&
            requires(const F& f, Index idx) {
                { f(idx) } -> std::convertible_to<Field<VS::D>>;
            };
    
    } // namespace detail


    using linalg::operator*;
    
    template <typename VS, detail::ForceField<VS> F>
    class GuoForcing {
        public:
            explicit GuoForcing(F force) noexcept(std::is_nothrow_move_constructible_v<F>) :
                force_{std::move(force)} {}



            [[nodiscard]] Field<VS::D> evalForceAtIndex(Index idx) const {
                return force_(idx);
            }


            static constexpr void correctVelocity(
                Field<VS::D>& u,
                Real one_over_rho,
                const Field<VS::D>& f_idx
            ) noexcept {
                using linalg::operator+=;
                u += HC::one_half * one_over_rho * f_idx;
            }


            [[nodiscard]] static constexpr Real computeSourceTerm(
                const Field<VS::D>& u, Real cu_over_cs2,
                PopIndex q, const Field<VS::D>& f_idx
            ) noexcept {
                using linalg::operator+;
                using linalg::operator-;
                const Direction<VS::D>& c           = VS::c[q];
                const Field<VS::D>      c_minus_u   = c - u;
                const Real              source_term = HC::one_over_cs2 * VS::w[q] * linalg::inner(
                    c_minus_u + (cu_over_cs2 * c),
                    f_idx
                );

                return source_term;
            }


            [[nodiscard]] static constexpr Real computeSourceTerm0(
                const Field<VS::D>& u, const Field<VS::D>& f_idx
            ) noexcept {
                constexpr Real minus_w0_over_cs2 = - VS::w[0] * HC::one_over_cs2;
                return minus_w0_over_cs2 * linalg::inner(u, f_idx);
            }

        private:
            using HC = velocity::HermiteConstants<VS>;
            const F force_;

    };

} // namespace lbm::forcing