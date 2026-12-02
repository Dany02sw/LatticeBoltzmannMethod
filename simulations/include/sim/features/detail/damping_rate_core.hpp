#pragma once

#include <lbm/types.hpp>

namespace sim::features::detail {

    [[nodiscard]] constexpr lbm::Real dampingRateCore(lbm::Real nu, lbm::Real k) noexcept {
        return nu * k * k;
    }

} // namespace sim::features::detail