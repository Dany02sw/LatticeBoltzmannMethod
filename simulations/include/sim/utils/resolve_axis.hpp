#pragma once

#include <cstddef>
#include <sim/utils/axes_checks.hpp>

namespace sim::utils {

    template <std::size_t AxisIdx>
    [[nodiscard]] consteval std::size_t resolveAxis() noexcept {
        return (AxisIdx == 0) ? 1 : 0;
    }

    template <std::size_t Axis1, std::size_t Axis2>
    [[nodiscard]] consteval std::size_t resolveOtherAxis3D() noexcept {
        return 3 - Axis1 - Axis2;
    }

} // namespace sim::utils