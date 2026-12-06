#pragma once

#include <utility>

#include <lbm/types.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/grid/utils/grid_index_range.hpp>


namespace lbm::grid {

    template <Dim D, typename T, Layout<D> L, GridField<T, D> F, IndexRange R>
    [[nodiscard]] GridBuffer<T> evalOnGrid(const L& layout, F&& f, R&& indices) {
        GridBuffer<T> grid_buffer(layout.gridVolume());
        for (Index idx : indices)
            grid_buffer[idx] = f(layout.idxToCoords(idx));
        return grid_buffer;
    }


    template <Dim D, typename T, Layout<D> L, GridField<T, D> F>
    [[nodiscard]] GridBuffer<T> evalOnGrid(const L& layout, F&& f) {
        return evalOnGrid<D, T>(layout, std::forward<F>(f), gridIndexRange(layout.gridVolume()));
    }

} // namespace lbm::grid