#pragma once

#include <lbm/types.hpp>

namespace lbm::collision::detail {

    [[nodiscard]] constexpr Real relax(Real value, Real target, Real omega) noexcept {
        return value - omega * (value - target);
    }

} // namespace lbm::collision::detail