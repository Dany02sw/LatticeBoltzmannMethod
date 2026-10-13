#pragma once

#include <lbm/types.hpp>

namespace lbm::grid::detail {

    template <Dim D>
    [[nodiscard]] constexpr Coords<D> cartesianCoords(Index idx, const Coords<D>& sizes) noexcept {
        Coords<D> c{};
        for (Dim d = D - 1; d >= 0; --d) {
            c[d] = idx % sizes[d];
            idx /= sizes[d];
        }
        return c;
    }

} // namespace lbm::grid::detail