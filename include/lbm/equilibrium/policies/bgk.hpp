#pragma once

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/equilibrium/policies/detail/equilibrium_core.hpp>

namespace lbm::equilibrium {
    
    template <velocity::VelocitySet VS>
    struct BGKPolicy {
        template <PopIndex Qq>
        [[nodiscard]] static constexpr Real compute(Real rho, Real u2_over_2cs2, Real cu_over_cs2) noexcept {
            constexpr Real wq = VS::w[Qq];
            return wq * rho * (Real(1) + detail::equilibriumCore<VS>(u2_over_2cs2, cu_over_cs2));
        }

        [[nodiscard]] static constexpr Real compute0(Real rho, Real u2_over_2cs2) noexcept {
            constexpr Real w0 = VS::w[0];
            return w0 * rho * (Real(1) - u2_over_2cs2);
        }
    };

} // namespace lbm::equilibrium