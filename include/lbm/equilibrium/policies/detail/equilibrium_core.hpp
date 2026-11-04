#pragma once

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>

namespace lbm::equilibrium::detail {

    template <velocity::VelocitySet VS>
    [[nodiscard]] constexpr Real equilibriumCore(Real u2_over_2cs2, Real cu_over_cs2) noexcept {
        return cu_over_cs2 * (Real(1) + Real(0.5) * cu_over_cs2) - u2_over_2cs2;
    }

} // namespace lbm::equilibrium::detail