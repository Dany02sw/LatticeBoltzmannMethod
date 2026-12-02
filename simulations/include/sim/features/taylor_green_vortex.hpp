#pragma once

#include <lbm/types.hpp>
#include <sim/features/detail/damping_rate_core.hpp>

namespace sim::features {

    [[nodiscard]] constexpr lbm::Real tgvVelocityDampingRate(lbm::Real nu, lbm::Real k) noexcept {
        return lbm::Real(2) * detail::dampingRateCore(nu, k);
    }

} // namespace sim::features