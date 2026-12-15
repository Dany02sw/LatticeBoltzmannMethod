#pragma once

#include <lbm/types.hpp>

namespace sim::features {

    [[nodiscard]] constexpr lbm::Real couetteVelocity(lbm::Real u_ref, lbm::Real p) noexcept {
        return u_ref * (lbm::Real(1) - p);
    }

    [[nodiscard]] constexpr lbm::Real poiseuilleVelocity(lbm::Real u_ref, lbm::Real p) noexcept {
        return u_ref * p;
    }

} // namespace sim::features