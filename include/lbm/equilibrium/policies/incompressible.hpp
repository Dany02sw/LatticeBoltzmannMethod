#pragma once

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/equilibrium/policies/detail/equilibrium_core.hpp>


namespace lbm::equilibrium {
    
    template <velocity::VelocitySet VS>
    class IncompressiblePolicy {
        public:
            explicit IncompressiblePolicy(Real rho_0) noexcept :
                rho_0_{rho_0} {}

            [[nodiscard]] constexpr Real compute(Real rho, Real u2_over_2cs2, Real cu_over_cs2, PopIndex q) const noexcept {
                return VS::w[q] * (rho + rho_0_ * detail::equilibriumCore<VS>(u2_over_2cs2, cu_over_cs2));
            }

            [[nodiscard]] constexpr Real compute0(Real rho, Real u2_over_2cs2) const noexcept {
                return VS::w[0] * (rho - rho_0_ * u2_over_2cs2);
            }
        
        private:
            const Real rho_0_;
    };

} // namespace lbm::equilibrium