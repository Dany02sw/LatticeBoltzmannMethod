#pragma once

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/equilibrium/policies/detail/equilibrium_core.hpp>

namespace lbm::equilibrium {
    
    template <velocity::VelocitySet VS>
    struct BGKPolicy {
        [[nodiscard]] static constexpr Real compute(Real rho, Real u2_over_2cs2, Real cu_over_cs2, PopIndex q) noexcept {
            return VS::w[q] * rho * (Real(1) + detail::equilibriumCore<VS>(u2_over_2cs2, cu_over_cs2));
        }

        [[nodiscard]] static constexpr Real compute0(Real rho, Real u2_over_2cs2) noexcept {
            return VS::w[0] * rho * (Real(1) - u2_over_2cs2);
        }
    };

} // namespace lbm::equilibrium