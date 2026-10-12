#pragma once

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>

namespace lbm::velocity {

    template <velocity::VelocitySet VS>
    [[nodiscard]] constexpr Direction<VS::D> velocityVector(PopIndex q) {
        if constexpr(VS::D == 1) return { VS::cx[q] };
        if constexpr(VS::D == 2) return { VS::cx[q], VS::cy[q] };
        if constexpr(VS::D == 3) return { VS::cx[q], VS::cy[q], VS::cz[q] };
    }

} // namespace lbm::velocity