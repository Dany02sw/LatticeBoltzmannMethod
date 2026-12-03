#pragma once

#include <lbm/types.hpp>
#include <sim/constants/constants.hpp>

namespace sim::features {

    [[nodiscard]] inline constexpr lbm::Real periodicDomainWaveNumber(lbm::Coord n) noexcept {
        return lbm::Real(2) * constants::real_pi / lbm::Real(n);
    }

} // namespace sim::features