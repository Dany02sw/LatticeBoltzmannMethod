#pragma once 

#include <algorithm>

#include <lbm/types.hpp>
#include <lbm/grids/concepts.hpp>

namespace lbm::grid::detail {

    template <Grid1D G>
    [[nodiscard]] GridSize computeInnerNodes(const G& g) noexcept {
        return std::max<GridSize>(0, g.nx() - 2);
    }

    template <Grid2D G>
    [[nodiscard]] GridSize computeInnerNodes(const G& g) noexcept {
        GridSize inner_x = std::max<GridSize>(0, g.nx() - 2);
        GridSize inner_y = std::max<GridSize>(0, g.ny() - 2);
        return inner_x * inner_y;
    }

    template <Grid3D G>
    [[nodiscard]] GridSize computeInnerNodes(const G& g) noexcept {
        GridSize inner_x = std::max<GridSize>(0, g.nx() - 2);
        GridSize inner_y = std::max<GridSize>(0, g.ny() - 2);
        GridSize inner_z = std::max<GridSize>(0, g.nz() - 2);
        return inner_x * inner_y * inner_z;
    }

} // namespace lbm::grid::detail