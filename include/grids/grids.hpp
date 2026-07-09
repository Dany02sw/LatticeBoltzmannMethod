#pragma once

#include <grids/detail/cartesian_grid.hpp>
#include <grids/detail/block_grid.hpp>
#include <grids/validation.hpp>
#include <velocity/velocity.hpp>
#include <velocity/validation.hpp>

namespace lbm::grid::detail {
    
    static_assert(Grid1D<CartesianGrid<velocity::D1Q3>>);
    static_assert(Grid2D<CartesianGrid<velocity::D2Q9>>);
    static_assert(Grid3D<CartesianGrid<velocity::D3Q19>>);

    static_assert(Grid2D<BlockGrid<velocity::D2Q9>>);
    static_assert(Grid3D<BlockGrid<velocity::D3Q19>>);

} // namespace lbm::grid::detail
