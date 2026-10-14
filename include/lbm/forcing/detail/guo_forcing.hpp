#pragma once

#include <lbm/types.hpp>
#include <lbm/linalg/linalg.hpp>
#include <lbm/forcing/concepts.hpp>
#include <lbm/velocity/hermite_constants.hpp>

namespace lbm::force {

    using linalg::operator+;
    using linalg::operator-;
    using linalg::operator*;
    using linalg::operator/;
    
    template <typename VS, typename F>
    class GuoForcing {
        public:
            explicit GuoForcing(F force, Real omega) noexcept :
                force_{std::move(force)}, one_minus_omega_half{(Real(1) - Real(0.5) * omega)} {}

            [[nodiscard]] Field<VS::D> correctVelocity(const Field<VS::D>& u_raw, Real rho, Index idx) const {
                const Field<VS::D> correction_term = force_(idx) / (Real(2)*rho);
                return u_raw + correction_term;
            }

            [[nodiscard]] Populations<VS::Q> computeSource(const Field<VS::D>& u, Index idx) const {
                const Field<VS::D> f_idx = force_(idx);
                Populations<VS::Q> source_term;

                for(PopIndex q = 0; q < VS::Q; ++q) {
                    const Direction<VS::D> cq         = VS::directions[q];
                    const Real             cq_times_u = linalg::inner(cq, u);
                    const Field<VS::D>     cq_minus_u = cq - u;
                    source_term[q] = one_minus_omega_half * VS::weights[q] * linalg::inner(
                        (k::one_over_cs2 * cq_minus_u) + (k::one_over_cs4 * cq_times_u * cq),
                        f_idx
                    );
                }

                return source_term;
            }

        private:
            using k = velocity::HermiteConstants<VS>;
            const F    force_;
            const Real one_minus_omega_half;

    };
} // namespace lbm::force