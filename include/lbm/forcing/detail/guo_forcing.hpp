#pragma once

#include <lbm/types.hpp>
#include <lbm/linalg/linalg.hpp>
#include <lbm/forcing/concepts.hpp>
#include <lbm/velocity/utils.hpp>

namespace lbm::force {

    using linalg::operator+;
    using linalg::operator-;
    using linalg::operator*;
    using linalg::operator/;
    
    template <typename VS, Force<VS> FF>
    class GuoForcing {
        public:
            explicit GuoForcing(FF force_, Real omega) :
                force{std::move(force_)}, one_minus_omega_half{(Real(1) - Real(0.5)*omega)} {}

            [[nodiscard]] Field<VS::D> correctVelocity(const Field<VS::D>& u_raw, Real rho, Index idx) const {
                const Field<VS::D> correction_term = force(idx)/(Real(2)*rho);
                return u_raw + correction_term;
            }

            [[nodiscard]] Populations<VS::Q> computeSource(const Field<VS::D>& u, Index idx) const {
                const Field<VS::D> F_idx = force(idx);
                Populations<VS::Q> source_term;

                for(PopIndex q = 0; q < VS::Q; ++q){
                    const Direction<VS::D> cq         = velocity::velocityVector<VS>(q);
                    const Real             cq_times_u = linalg::inner(cq, u);
                    const Field<VS::D>     cq_minus_u = cq - u;
                    source_term[q] = one_minus_omega_half * VS::weights[q] * linalg::inner(
                        cq_minus_u/VS::CS2 + (cq_times_u*cq)/(VS::CS2*VS::CS2),
                        F_idx
                    );
                }

                return source_term;
            }

        private:
            const FF force;
            Real one_minus_omega_half;

    };
} // namespace lbm::force