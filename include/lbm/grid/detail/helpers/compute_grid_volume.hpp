#pragma once

#include <lbm/types.hpp>

namespace lbm::grid::detail {

    template <Dim D>
    [[nodiscard]] constexpr BufferSize computeGridVolume(const Coords<D>& sizes) noexcept {
        BufferSize grid_volume = 1;
        for (Dim d = 0; d < D; ++d)
            grid_volume *= sizes[d];
        return grid_volume;
    }

} // namespace lbm::grid::detail