#pragma once

#include <concepts>
#include <type_traits>

#include <lbm/types.hpp>
#include <lbm/linalg/operators/elementwise/sum.hpp>
#include <lbm/linalg/operators/elementwise/sum_in_place.hpp>
#include <lbm/linalg/operators/elementwise/product.hpp>
#include <lbm/linalg/operators/inner.hpp>
#include <lbm/forcing/concepts.hpp>
#include <lbm/velocity/hermite_constants.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/velocity/linalg/c_scale.hpp>
#include <lbm/velocity/linalg/peculiar.hpp>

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


            template <PopIndex Qq>
            [[nodiscard]] static constexpr Real computeSourceTerm(
                const Field<VS::D>& u, Real cu_over_cs2, const Field<VS::D>& f_idx
            ) noexcept {
                using linalg::operator+;
                constexpr Real wq_over_cs2 = VS::w[Qq] * HC::one_over_cs2;
                const Field<VS::D> c_minus_u           = velocity::peculiar<VS, Qq>(u);
                const Field<VS::D> cu_over_cs2_times_c = velocity::cScale<VS, Qq>(cu_over_cs2);
                const Real source_term = wq_over_cs2 * linalg::inner(
                    c_minus_u + cu_over_cs2_times_c,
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