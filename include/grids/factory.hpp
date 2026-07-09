#pragma once

#include <velocity/validation.hpp>
#include <grids/grids.hpp>

namespace lbm::grid {

    enum class Kind { CARTESIAN, BLOCK };

    template <velocity::VelocitySet VS, Kind GK>
    struct Traits;

    template <velocity::VelocitySet VS>
    struct Traits<VS, Kind::CARTESIAN> { using type = CartesianGrid<VS>; };

    template <velocity::VelocitySet VS>
    struct Traits<VS, Kind::BLOCK> { using type = BlockGrid<VS>; };


    // TODO(MPI): this is the single point where domain splitting and halo
    // sizing will be introduced. The solver always receives a complete local
    // grid and never knows whether it is running on one or many processes.


    template <Kind GK, velocity::VelocitySet1D VS>
    auto makeGrid(int nx){
        return typename Traits<VS, GK>::type(nx);
    }

    template <Kind GK, velocity::VelocitySet2D VS>
    auto makeGrid(int nx, int ny, int bs = 8){
        if constexpr(GK == Kind::CARTESIAN)
            return typename Traits<VS, GK>::type(nx, ny);
        if constexpr(GK == Kind::BLOCK)
            return typename Traits<VS, GK>::type(nx, ny, bs);
    }

    template <Kind GK, velocity::VelocitySet3D VS>
    auto makeGrid(int nx, int ny, int nz, int bs = 8){
        if constexpr(GK == Kind::CARTESIAN)
            return typename Traits<VS, GK>::type(nx, ny, nz);
        if constexpr(GK == Kind::BLOCK)
            return typename Traits<VS, GK>::type(nx, ny, nz, bs);  
    }


} // namespace lbm::grid