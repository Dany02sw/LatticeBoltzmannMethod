#pragma once

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grids/grids.hpp>

namespace lbm::grid {

    enum class Kind { Cartesian, Block };

    template <velocity::VelocitySet VS, Kind GK>
    struct Traits;

    template <velocity::VelocitySet VS>
    struct Traits<VS, Kind::Cartesian> { using type = CartesianGrid<VS>; };

    template <velocity::VelocitySet VS>
    struct Traits<VS, Kind::Block> { using type = BlockGrid<VS>; };


    template <Kind GK, velocity::VelocitySet1D VS>
    [[nodiscard]] auto makeGrid(GridSize nx) {
        return typename Traits<VS, GK>::type(nx);
    }

    template <Kind GK, velocity::VelocitySet2D VS>
    [[nodiscard]] auto makeGrid(GridSize nx, GridSize ny, GridSize bs = 8) {
        return typename Traits<VS, GK>::type(nx, ny, bs);
    }

    template <Kind GK, velocity::VelocitySet3D VS>
    [[nodiscard]] auto makeGrid(GridSize nx, GridSize ny, GridSize nz, GridSize bs = 8) {
        return typename Traits<VS, GK>::type(nx, ny, nz, bs);  
    }


} // namespace lbm::grid