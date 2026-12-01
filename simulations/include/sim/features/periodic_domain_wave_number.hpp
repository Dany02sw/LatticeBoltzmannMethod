#pragma once

#include <numbers>

#include <lbm/types.hpp>

namespace sim::features {

    [[nodiscard]] inline constexpr lbm::Real periodicDomainWaveNumber(lbm::Coord n) noexcept {
        return lbm::Real(2) * std::numbers::pi_v<lbm::Real> / lbm::Real(n);
    }

} // namespace sim::features