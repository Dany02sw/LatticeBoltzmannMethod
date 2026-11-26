#pragma once

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>

namespace sim::features {

    struct AcousticWaveParams{
        lbm::Real rho_bar;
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

} // namespace sim::features