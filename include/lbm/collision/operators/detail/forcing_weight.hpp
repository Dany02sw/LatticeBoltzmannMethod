#pragma once

#include <lbm/types.hpp>

namespace lbm::collision::detail {

    [[nodiscard]] inline constexpr Real forcingWeight(Real omega) noexcept {
        return Real(1) - Real(0.5) * omega;
    }

} // namespace lbm::collision::detail