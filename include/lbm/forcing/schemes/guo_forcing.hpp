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

namespace lbm::force {

    namespace detail {
    
        template <typename F, typename VS>
        concept ForceField = 
            velocity::VelocitySet<VS> &&
            requires(const F& f, Index idx) {
                { f(idx) } -> std::same_as<Field<VS::D>>;
            };
    
    } // namespace detail

    
    template <typename VS, detail::ForceField<VS> F>
    class GuoForcing {
        public:
            explicit GuoForcing(F force) noexcept(std::is_nothrow_move_constructible_v<F>) :
                force_{std::move(force)} {}



            [[nodiscard]] Field<VS::D> evalForceAtIndex(Index idx) const noexcept {
                return force_(idx);
            }


            [[nodiscard]] static constexpr Field<VS::D> correctVelocity(
                Field<VS::D>& u,
                Real one_over_rho,
                const Field<VS::D>& f_idx
            ) noexcept {
                using linalg::operator+=;
                u += k::one_half * one_over_rho * f_idx;
                return u;
            }


            [[nodiscard]] static constexpr Real computeSourceTerm(
                const Field<VS::D>& u,
                PopIndex q,
                const Field<VS::D>& f_idx
            ) {
                using linalg::operator+;
                using linalg::operator-;
                using linalg::operator*;
                const Direction<VS::D>& cq          = VS::directions[q];
                const Real              cq_times_u  = linalg::inner(cq, u);
                const Field<VS::D>      cq_minus_u  = cq - u;
                const Real              source_term = VS::weights[q] * linalg::inner(
                    (k::one_over_cs2 * cq_minus_u) + (k::one_over_cs4 * cq_times_u * cq),
                    f_idx
                );

                return source_term;
            }

        private:
            using k = velocity::HermiteConstants<VS>;
            const F force_;

    };

} // namespace lbm::force