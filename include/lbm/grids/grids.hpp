#pragma once

#include <lbm/grids/models/cartesian_grid.hpp>
#include <lbm/grids/models/block_grid.hpp>
#include <lbm/grids/concepts.hpp>
#include <lbm/velocity/velocity.hpp>

namespace lbm::grid::detail {
    
    static_assert(Grid1D<CartesianGrid<velocity::D1Q3>>);
    static_assert(Grid2D<CartesianGrid<velocity::D2Q9>>);
    static_assert(Grid3D<CartesianGrid<velocity::D3Q19>>);

    static_assert(Grid2D<BlockGrid<velocity::D2Q5>>);
    static_assert(Grid3D<BlockGrid<velocity::D3Q27>>);

} // namespace lbm::grid::detail
