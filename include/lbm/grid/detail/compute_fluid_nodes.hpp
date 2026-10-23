#pragma once

#include <vector>

#include <lbm/types.hpp>
#include <lbm/grid/utils/for_each_coord.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/linalg/operators/reduction.hpp>
#include <lbm/linalg/operators/binary/product_op.hpp>


namespace lbm::grid::detail {

    template <Dim D, Layout<D> L>
    [[nodiscard]] std::vector<bool> markSolidNodes(const L& layout, const std::vector<Coords<D>>& solid_nodes) {
        const GridVolume grid_volume = layout.gridVolume();
        std::vector<bool> is_solid(grid_volume, false);
        for (const Coords<D>& coords : solid_nodes)
            is_solid[layout.nodeIndex(coords)] = true;
        return is_solid;
    } 


    [[nodiscard]] inline std::vector<Index> buildFluidNodes(const std::vector<bool>& is_solid) {
        const GridVolume grid_volume = GridVolume(is_solid.size());
        std::vector<Index> fluid_nodes;
        fluid_nodes.reserve(grid_volume);
        for (Index idx = 0; idx < grid_volume; ++idx)
            if (!is_solid[idx])
                fluid_nodes.emplace_back(idx);
        return fluid_nodes;
    }


    template <Dim D, Layout<D> L>
    [[nodiscard]] std::vector<Index> computeFluidNodes(const L& layout, const std::vector<Coords<D>>& solid_nodes) {
        return buildFluidNodes(markSolidNodes(layout, solid_nodes));
    } 


} // namespace lbm::grid::detail