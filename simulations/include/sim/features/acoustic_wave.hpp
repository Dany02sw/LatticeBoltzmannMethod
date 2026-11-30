#pragma once

#include <numbers>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>

namespace sim::features {

    struct AcousticWaveParams{
        lbm::Real delta_rho;
        lbm::Real k;
    };

    template <lbm::Dim D>
    [[nodiscard]] constexpr lbm::Real acousticDampingCoefficient(lbm::Real nu) noexcept {
        if constexpr (D == 1) {
            return nu;
        } else {
            static_assert(D == 1, "Placeholder: acoustic damping coefficient not yet written for D > 1");
        }
    }

    [[nodiscard]] inline constexpr lbm::Real acousticWaveNumber(lbm::Coord n) noexcept {
        return lbm::Real(2) * std::numbers::pi_v<lbm::Real> / lbm::Real(n);
    }

} // namespace sim::features