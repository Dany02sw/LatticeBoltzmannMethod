#pragma once

#include <lbm/types.hpp>

namespace sim::utils {

    template <lbm::Dim D, std::size_t FlowAxis>
    [[nodiscard]] constexpr lbm::Coords<D> crossSectionCenter(lbm::Coord radius) noexcept {
        lbm::Coords<D> center{};
        for (lbm::Dim d = 0; d < D; ++d)
            if (d != FlowAxis) center[d] = radius;
        return center;
    }

} // namespace sim::utils