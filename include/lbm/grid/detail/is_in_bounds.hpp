#pragma once

#include <lbm/types.hpp>

namespace lbm::grid::detail {

    template <Dim D>
    [[nodiscard]] constexpr bool isInBounds(const Coords<D>& coords, const Coords<D>& sizes) noexcept {
        for (Dim d = 0; d < D; ++d)
            if (coords[d] < 0 || coords[d] >= sizes[d])
                return false;
        return true;
    }

} // namespace lbm::grid::detail