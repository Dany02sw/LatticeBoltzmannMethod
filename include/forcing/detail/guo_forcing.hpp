#pragma once

#include <array>

#include <alias>
#include <linalg/inner.hpp>
#include <linalg/sum.hpp>
#include <linalg/with_scalar.hpp>
#include <forcing/validation.hpp>
#include <equilibrium/detail/utils.hpp>

namespace lbm::force {

    using linalg::operator+;
    using linalg::operator-;
    using linalg::operator*;
    using linalg::operator/;
    
    template <typename VS, Force<VS> FF>
    struct GuoForcing{

        private:
            const FF force;
            Real one_minus_omega_half;

        public:
            explicit GuoForcing(FF force_, Real omega) :
                force{std::move(force_)}, one_minus_omega_half{(1.0 - 0.5*omega)} {}

            Field<VS::D> correctVelocity(const Field<VS::D>& u_raw, Real rho, Index idx) const {
                const auto correction_term = force(idx)/(2.0*rho);
                return u_raw + correction_term;
            }

            Field<VS::Q> computeSource(const Field<VS::D>& u, Index idx) const {
                const auto F_idx = force(idx);
                Field<VS::Q> source_term;

                for(int q = 0; q < VS::Q; ++q){
                    const auto cq         = equilibrium::velocityVector<VS>(q);
                    const Real cq_times_u = linalg::inner(cq, u);
                    const Real cq_minus_u = cq - u;
                    source_term[q] = one_minus_omega_half*VS::weights[q]*linalg::inner(
                        cq_minus_u/VS::CS2 + (cq_times_u*cq)/(VS::CS2*VS::CS2),
                        F_idx
                    );
                }

                return source_term;
            }

        

    };
} // namespace lbm::force