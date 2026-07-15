#pragma once

#include <array>

#include <linalg/inner.hpp>
#include <linalg/sum.hpp>
#include <forcing/validation.hpp>
#include <equilibrium/detail/utils.hpp>

namespace lbm::force {

    using linalg::operator+;
    using linalg::operator-;
    
    template <typename VS, Force<VS> F>
    struct GuoForcing{
        public:

            explicit GuoForcing(F force_, double omega) :
                force{std::move(force_)}, one_minus_omega_half{(1.0 - 0.5*omega)} {}

            std::array<double, VS::D> correctVelocity(const std::array<double VS::D>& u_raw,
                    double rho, int idx) const {
                double scale_coeff = 1.0/2.0*rho;
                const auto F_idx = force(idx);
                auto u = u_raw;
                for(d = 0; d < VS::D; ++d)
                    u[d] += scale_coeff*F[d];

                return u;
            }

            std::array<double, VS::Q> computeSource(const std::array<double VS::D>& u, int idx) const {
                for(int q = 0; q < VS::Q; ++q){
                    const auto cq           = equilibrium::velocityVector<VS>(q);
                    const double cq_times_u = linalg::inner(cq, u);
                    const double cq_minus_u = cq - u;
                }
            }

        private:
            
            const F force;
            double one_minus_omega_half;

    };
} // namespace lbm::force