#pragma once

#include <lbm/types.hpp>

namespace sim::validation {

    [[nodiscard]] inline constexpr lbm::Iteration gridConvergenceMaxIt(
        lbm::Iteration max_it_base, lbm::Coord n_current, lbm::Coord n_base
    ) noexcept {
        return max_it_base * (n_current * n_current) / (n_base * n_base);
    }


    [[nodiscard]] inline constexpr lbm::Iteration machConvergenceMaxIt(
        lbm::Iteration max_it_base, lbm::Real u_current, lbm::Real u_base
    ) noexcept {
        return max_it_base * (u_base / u_current);
    }

} // namespace sim::validation