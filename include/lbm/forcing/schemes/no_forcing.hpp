#pragma once

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>

namespace lbm::force {
    
    template <velocity::VelocitySet VS>
    struct NoForcing {
        [[nodiscard]] static constexpr Field<VS::D> correctVelocity(
            const Field<VS::D>& u_raw,
            Real/*rho*/,
            Index /*idx*/
        ) noexcept {
            return u_raw;
        }

        [[nodiscard]] static constexpr Populations<VS::Q> computeSourceTerm(
            const Field<VS::D>& /*u*/,
            Index /*idx*/
        ) noexcept {
            return {};
        } 
    };

} // namespace lbm::force