#pragma once

#include <lbm/types.hpp>

namespace lbm::grid::detail {

    template <Dim D>
    [[nodiscard]] constexpr Index cartesianIndex(const Coords<D>& coords, const Coords<D>& sizes) noexcept {
        Index idx = coords[0];
        for (Dim d = 1; d < D; ++d)
            idx = idx * sizes[d] + coords[d];
        return idx;
    }

} // namespace lbm::grid::detail