#pragma once

#include <lbm/types.hpp>

namespace sim::utils {

    template <lbm::Dim D>
    [[nodiscard]] constexpr lbm::Coords<D> minSideCenter(const lbm::Coords<D>& sizes) noexcept {
        lbm::Coord m = sizes[0];
        for (lbm::Dim d = 1; d < D; ++d) if (sizes[d] < m) m = sizes[d];
        lbm::Coords<D> center{};
        for (lbm::Dim d = 0; d < D; ++d) center[d] = m / 2;
        return center;
    }

} // namespace sim::utils