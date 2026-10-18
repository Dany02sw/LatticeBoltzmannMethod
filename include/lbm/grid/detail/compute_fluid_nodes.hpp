#pragma once

#include <vector>

#include <lbm/types.hpp>
#include <lbm/grid/utils/for_each_coord.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/linalg/operators/reduction.hpp>
#include <lbm/linalg/operators/binary/product_op.hpp>


namespace lbm::grid::detail {

    template <Dim D, Layout<D> L>
    [[nodiscard]] std::vector<Index> computeFluidNodes(const L& layout) {
        const Coords<D>& sizes = layout.sizes();
        const GridVolume grid_volume = layout.gridVolume();
        std::vector<Index> nodes;
        nodes.reserve(grid_volume);
        forEachCoord(
            sizes,
            [&](const Coords<D>& coords) {
                for (Dim d = 0; d < D; ++d)
                    if (coords[d] == 0 || coords[d] == (sizes[d] - 1))
                        return;
                nodes.push_back(layout.nodeIndex(coords));
            }
        );
        return nodes;
    }

} // namespace lbm::grid::detail