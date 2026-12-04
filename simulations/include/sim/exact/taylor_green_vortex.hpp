#pragma once

#include <lbm/types.hpp>
#include <sim/features/taylor_green_vortex.hpp>
#include <sim/exact/utils/wave_components.hpp>

namespace sim::exact {

    struct TaylorGreenVortexPrecompute {
        lbm::Real scaled_u_exp_term;
        lbm::Real scaled_rho_exp_term;
    };

    template <lbm::Dim D>
    class TaylorGreenVortex2DExactSolution {
        static_assert(D == 2, "Taylor Green Vortex admits an exact solution only for D = 2");
        
        public:
            explicit TaylorGreenVortex2DExactSolution(
                lbm::Real rho_0, lbm::Real u_0, lbm::Real nu, lbm::Real cs2, lbm::Real k
            ) noexcept :
                rho_0_{rho_0}, u_0_{u_0}, k_{k}, two_k_{lbm::Real(2) * k_},
                u_damping_rate_{features::tgvVelocityDampingRate(nu, k_)}, rho_damping_rate_{lbm::Real(2) * u_damping_rate_},
                rho_prefactor_{rho_0_ * u_0_ * u_0_ / (lbm::Real(4) * cs2)} {}

            [[nodiscard]] TaylorGreenVortexPrecompute precompute(lbm::Iteration t) const noexcept {
                return {
                    .scaled_u_exp_term   = scaledExpMinusRateT(u_0_, u_damping_rate_ , t),
                    .scaled_rho_exp_term = scaledExpMinusRateT(rho_prefactor_, rho_damping_rate_, t)
                };
            }


            [[nodiscard]] lbm::Real rho(const lbm::Coords<2>& c, TaylorGreenVortexPrecompute p) const noexcept {
                return rho_0_ - cosKSum<0, 1>(two_k_, c) * p.scaled_rho_exp_term ;
            }

            [[nodiscard]] lbm::Field<2> u(const lbm::Coords<2>& c, TaylorGreenVortexPrecompute p) const noexcept {
                lbm::Field<2> u{};
                u[0] = - sinKC1cosKC2<1, 0>(k_, c) * p.scaled_u_exp_term;
                u[1] =   sinKC1cosKC2<0, 1>(k_, c) * p.scaled_u_exp_term;
                return u;
            }


        private:
            lbm::Real rho_0_;
            lbm::Real u_0_;
            lbm::Real k_;
            lbm::Real two_k_;
            lbm::Real u_damping_rate_;
            lbm::Real rho_damping_rate_;
            lbm::Real rho_prefactor_;

    };

} // namespace sim::exact