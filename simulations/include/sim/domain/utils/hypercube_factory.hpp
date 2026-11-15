#pragma once

#include <lbm/types.hpp>

namespace sim::domain::utils {

    template <lbm::Dim D>
    [[nodiscard]] constexpr auto makeHypercube(lbm::Coord n) noexcept {
        lbm::Coords<D> hypercube;
        hypercube.fill(n);
        return hypercube;
    }

} // namespace sim::domain::utils