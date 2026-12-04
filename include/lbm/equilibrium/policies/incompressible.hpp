#pragma once

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/equilibrium/policies/detail/equilibrium_core.hpp>


namespace lbm::equilibrium {
    
    template <velocity::VelocitySet VS>
    class Incompressible {
        public:
            explicit Incompressible(Real rho_0) noexcept :
                rho_0_{rho_0}, one_over_rho_0_{Real(1) / rho_0_} {}

            [[nodiscard]] static constexpr Incompressible fromReferenceDensity(Real rho_0) noexcept {
                return Incompressible{rho_0};
            }

            [[nodiscard]] constexpr Real compute(Real, Real aux, Real cu_over_cs2, PopIndex q) const noexcept {
                return detail::computeCore(VS::w[q], aux, rho_0_, cu_over_cs2);
            }

            [[nodiscard]] static constexpr Real compute0(Real aux) noexcept {
                return detail::computeCore0(VS::w[0], aux);
            }

            [[nodiscard]] constexpr Real precomputeAux(Real rho, Real u2_over_2cs2) const noexcept {
                return detail::precomputeAux(rho, rho_0_, u2_over_2cs2);
            }

            [[nodiscard]] constexpr Real oneOverRhoRef(Real) const noexcept {
                return one_over_rho_0_;
            }
        
        private:
            const Real rho_0_;
            const Real one_over_rho_0_;
    };

} // namespace lbm::equilibrium