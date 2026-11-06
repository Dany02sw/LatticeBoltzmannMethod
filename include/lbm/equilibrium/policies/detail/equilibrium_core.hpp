#pragma once

#include <lbm/types.hpp>

namespace lbm::equilibrium::detail {

    [[nodiscard]] inline constexpr Real computeCore(Real w, Real aux, Real rho_ref, Real cu_over_cs2) noexcept {
        return w * (aux + rho_ref * cu_over_cs2 * (Real(1) + Real(0.5) * cu_over_cs2));
    }

    [[nodiscard]] inline constexpr Real computeCore0(Real w, Real aux) noexcept {
        return w * aux;
    }

    [[nodiscard]] inline constexpr Real precomputeAux(Real rho, Real rho_ref, Real u2_over_2cs2) noexcept {
        return rho - rho_ref * u2_over_2cs2;
    }

} // namespace lbm::equilibrium::detail