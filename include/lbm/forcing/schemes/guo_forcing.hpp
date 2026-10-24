#pragma once

#include <concepts>
#include <type_traits>

#include <lbm/types.hpp>
#include <lbm/linalg/operators/elementwise.hpp>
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

    using linalg::operator+;
    using linalg::operator-;
    using linalg::operator*;
    using linalg::operator/;
    
    template <typename VS, detail::ForceField<VS> F>
    class GuoForcing {
        public:
            explicit GuoForcing(F force, Real omega) noexcept(std::is_nothrow_move_constructible_v<F>) :
                force_{std::move(force)}, one_minus_omega_half_{(k::one - k::one_half * omega)} {}

            [[nodiscard]] Field<VS::D> correctVelocity(const Field<VS::D>& u_raw, Real rho, Index idx) const {
                const Field<VS::D> correction_term = force_(idx) / (Real(2) * rho);
                return u_raw + correction_term;
            }

            [[nodiscard]] Populations<VS::Q> computeSourceTerm(const Field<VS::D>& u, Index idx) const {
                const Field<VS::D> f_idx = force_(idx);
                Populations<VS::Q> source_term;

                for(PopIndex q = 0; q < VS::Q; ++q) {
                    const Direction<VS::D> cq         = VS::directions[q];
                    const Real             cq_times_u = linalg::inner(cq, u);
                    const Field<VS::D>     cq_minus_u = cq - u;
                    source_term[q] = one_minus_omega_half_ * VS::weights[q] * linalg::inner(
                        (k::one_over_cs2 * cq_minus_u) + (k::one_over_cs4 * cq_times_u * cq),
                        f_idx
                    );
                }

                return source_term;
            }

        private:
            using k = velocity::HermiteConstants<VS>;
            const F    force_;
            const Real one_minus_omega_half_;

    };
} // namespace lbm::force