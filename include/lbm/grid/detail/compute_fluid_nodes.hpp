#pragma once

#include <lbm/types.hpp>
#include <lbm/grid/concepts.hpp>


namespace lbm::grid::detail {

    template <Dim D, Layout<D> L>
    [[nodiscard]] GridBuffer<bool> markSolidNodes(const L& layout, const GridBuffer<Coords<D>>& solid_nodes) {
        const GridVolume grid_volume = layout.gridVolume();
        GridBuffer<bool> is_solid(grid_volume, false);
        for (const Coords<D>& coords : solid_nodes)
            is_solid[layout.nodeIndex(coords)] = true;
        return is_solid;
    } 


    [[nodiscard]] inline GridBuffer<Index> buildFluidNodes(const GridBuffer<bool>& is_solid) {
        const GridVolume grid_volume = GridVolume(is_solid.size());
        GridBuffer<Index> fluid_nodes;
        fluid_nodes.reserve(grid_volume);
        for (Index idx = 0; idx < grid_volume; ++idx)
            if (!is_solid[idx])
                fluid_nodes.emplace_back(idx);
        return fluid_nodes;
    }

} // namespace lbm::grid::detail