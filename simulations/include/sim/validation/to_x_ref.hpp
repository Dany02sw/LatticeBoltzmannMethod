#pragma once

#include <cmath>
#include <lbm/types.hpp>

namespace sim::validation {

    [[nodiscard]] inline constexpr lbm::Real toUniformGridXRef(lbm::Coord n_nodes, lbm::Real l) noexcept {
        return l / n_nodes;
    }


    [[nodiscard]] inline constexpr lbm::Real toMachXRef(lbm::Real u, lbm::Real cs) noexcept {
        return u / cs;
    }


    template <lbm::Real CS2>
    [[nodiscard]] lbm::Real toMachXRef(lbm::Real u) noexcept {
        return u / std::sqrt(CS2);
    }

} // namespace sim::validation