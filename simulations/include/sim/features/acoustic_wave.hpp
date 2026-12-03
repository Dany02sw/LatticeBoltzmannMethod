#pragma once

#include <lbm/types.hpp>
#include <sim/features/detail/damping_rate_core.hpp>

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

    template <lbm::Dim D>
    [[nodiscard]] constexpr lbm::Real acousticWaveDampingRate(lbm::Real nu, lbm::Real k) noexcept {
        return lbm::Real(0.5) * detail::dampingRateCore(acousticDampingCoefficient<D>(nu), k);
    }


    [[nodiscard]] constexpr lbm::Real waveAngularFrequency(lbm::Real cs, lbm::Real k) noexcept {
        return cs * k;
    }

} // namespace sim::features