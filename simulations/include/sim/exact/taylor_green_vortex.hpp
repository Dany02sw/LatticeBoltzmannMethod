#pragma once

#include <cstddef>
#include <cmath>
#include <lbm/types.hpp>
#include <sim/exact/detail/wrap_exact.hpp>

namespace sim::exact {

    struct TaylorGreenVortexPrecompute {
        lbm::Real u_exp_term;
        lbm::Real rho_exp_term;
    };

    template <lbm::Dim D>
    class TaylorGreenVortex2DExactSolution {
        static_assert(D == 2, "Taylor Green Vortex admits an exact solution only for D = 2");
        
        public:
            explicit TaylorGreenVortex2DExactSolution(
                lbm::Real rho_0, lbm::Real u_0, lbm::Real nu, lbm::Real cs2, lbm::Real k
            ) noexcept :
                rho_0_{rho_0}, u_0_{u_0}, k_{k},
                u_damping_rate_{lbm::Real(2) * nu * k_ * k_}, rho_damping_rate_{lbm::Real(2) * u_damping_rate_},
                rho_prefactor_{rho_0_ * u_0_ * u_0_ / (lbm::Real(4) * cs2)} {}

            [[nodiscard]] TaylorGreenVortexPrecompute precompute(lbm::Iteration t) const noexcept {
                return {
                    .u_exp_term   = std::exp(- u_damping_rate_ * t),
                    .rho_exp_term = std::exp(- rho_damping_rate_ * t)
                };
            }


            [[nodiscard]] lbm::Real rho(const lbm::Coords<2>& coords, TaylorGreenVortexPrecompute p) const noexcept {
                return rho_0_ - rho_prefactor_ * (cos2kx(coords) + cos2ky(coords)) * p.rho_exp_term ;
            }

            [[nodiscard]] lbm::Field<2> u(const lbm::Coords<2>& coords, TaylorGreenVortexPrecompute p) const noexcept {
                lbm::Field<2> u{};
                u[0] = - u_0_ * std::cos(kx(coords)) * std::sin(ky(coords)) * p.u_exp_term;
                u[1] =   u_0_ * std::sin(kx(coords)) * std::cos(ky(coords)) * p.u_exp_term;
                return u;
            }

            [[nodiscard]] auto wrapDensityExact(lbm::Iteration it) const noexcept {
                return detail::wrapExact<D>(
                    *this, it,
                    [] (const auto& self, const lbm::Coords<D>& c, auto p) { return self.rho(c, p); }
                );
            }

            [[nodiscard]] auto wrapVelocityExact(lbm::Iteration it) const noexcept {
                return detail::wrapExact<D>(
                    *this, it,
                    [] (const auto& self, const lbm::Coords<D>& c, auto p) { return self.u(c, p); }
                );
            }

        private:
            lbm::Real rho_0_;
            lbm::Real u_0_;
            lbm::Real k_;
            lbm::Real u_damping_rate_;
            lbm::Real rho_damping_rate_;
            lbm::Real rho_prefactor_;

            template <std::size_t CoordComponent>
            [[nodiscard]] constexpr lbm::Real kc(const lbm::Coords<2>& coords) const noexcept {
                return k_ * coords[CoordComponent];
            }
            [[nodiscard]] constexpr lbm::Real kx(const lbm::Coords<2>& c) const noexcept { return kc<0>(c); }
            [[nodiscard]] constexpr lbm::Real ky(const lbm::Coords<2>& c) const noexcept { return kc<1>(c); }

            template <std::size_t CoordComponent>
            [[nodiscard]] lbm::Real cos2kc(const lbm::Coords<2>& coords) const noexcept {
                return std::cos(lbm::Real(2) * kc<CoordComponent>(coords));
            }
            [[nodiscard]] lbm::Real cos2kx(const lbm::Coords<2>& coords) const noexcept { return cos2kc<0>(coords); }
            [[nodiscard]] lbm::Real cos2ky(const lbm::Coords<2>& coords) const noexcept { return cos2kc<1>(coords); }

    };

} // namespace sim::exact