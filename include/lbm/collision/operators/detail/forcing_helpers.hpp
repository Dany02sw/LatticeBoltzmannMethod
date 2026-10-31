#pragma once

#include <lbm/types.hpp>

namespace lbm::collision::detail {

    [[nodiscard]] inline constexpr Real forcingContribution(Real weight, Real src) noexcept {
        return weight * src;
    }
    

    [[nodiscard]] inline constexpr Real forcingWeight(Real omega) noexcept {
        return Real(1) - Real(0.5) * omega;
    }

} // namespace lbm::collision::detail