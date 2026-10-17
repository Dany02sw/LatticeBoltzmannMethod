#pragma once

#include <vector>

#include <lbm/types.hpp>
#include <lbm/grid/detail/for_each_coord.hpp>
#include <lbm/linalg/operators/elementwise/subtraction.hpp>
#include <lbm/linalg/operators/reduction.hpp>
#include <lbm/linalg/operators/detail/policies/product_op.hpp>

namespace lbm::grid::detail {

    template <Dim D>
    [[nodiscard]] std::vector<Index> computeFluidNodes(const Coords<D>& sizes) {
        const GridVolume grid_volume = linalg::reduction<linalg::detail::ProductOp>(sizes);
        std::vector<Index> nodes;
        nodes.reserve(grid_volume);
        forEachCoord(
            sizes,
        [&](const Coords<D>& coords) {
            if()
        });
        return nodes;
    }

} // namespace lbm::grid::detail