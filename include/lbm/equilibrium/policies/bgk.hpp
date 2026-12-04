#pragma once

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/equilibrium/policies/detail/equilibrium_core.hpp>

namespace lbm::equilibrium {
    
    template <velocity::VelocitySet VS>
    struct BGK {
        [[nodiscard]] static constexpr BGK fromReferenceDensity(Real) noexcept { return BGK{}; }
        
        [[nodiscard]] static constexpr Real compute(Real rho, Real aux, Real cu_over_cs2, PopIndex q) noexcept {
            return detail::computeCore(VS::w[q], aux, rho, cu_over_cs2);
        }

        [[nodiscard]] static constexpr Real compute0(Real aux) noexcept {
            return detail::computeCore0(VS::w[0], aux);
        }

        [[nodiscard]] static constexpr Real precomputeAux(Real rho, Real u2_over_2cs2) noexcept {
            return detail::precomputeAux(rho, rho, u2_over_2cs2);
        }

        [[nodiscard]] static constexpr Real oneOverRhoRef(Real rho) noexcept {
            return Real(1) / rho;
        }
    };

} // namespace lbm::equilibrium