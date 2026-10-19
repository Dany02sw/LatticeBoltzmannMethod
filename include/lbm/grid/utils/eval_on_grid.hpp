#pragma once

#include <lbm/types.hpp>
#include <lbm/grid/concepts.hpp>

namespace lbm::grid {

    template <Dim D, typename T, Layout<D> L, GridField<T, D> F>
    [[nodiscard]] GridBuffer<T> evalOnGrid(const L& layout, F&& f) {
        const GridVolume grid_volume = layout.gridVolume();
        GridBuffer<T> grid_buffer;
        grid_buffer.reserve(grid_volume);
        for (Index idx = 0; idx < grid_volume; ++idx) {
            const Coords<D> current_coords = layout.idxToCoords(idx);
            grid_buffer.emplace_back(f(current_coords));
        }
        return grid_buffer;
    }

} // namespace lbm::grid