#pragma once

#include <lbm/velocity/velocity.hpp>
#include <lbm/grid/grid.hpp>
#include <lbm/bcs/concepts.hpp>

#include <lbm/bcs/policies/periodic.hpp>
#include <lbm/bcs/policies/bounceback.hpp>

namespace lbm::bcs::detail {

    using VS1 = velocity::D1Q3;
    using G1  = grid::CartesianGrid<VS1, VS1::D>;

    using VS2 = velocity::D2Q5;
    using G2  = grid::CartesianGrid<VS2>;

    using VS3 = velocity::D3Q27;
    using G3  = grid::BlockGrid<VS3>;


    static_assert(BCPolicy1D<PeriodicBC<VS1>, G1>);
    static_assert(BCPolicy2D<PeriodicBC<VS2>, G2>);
    static_assert(BCPolicy3D<PeriodicBC<VS3>, G3>);

    static_assert(BCPolicy1D<BouncebackBC<VS1>, G1>);
    static_assert(BCPolicy2D<BouncebackBC<VS2>, G2>);
    static_assert(BCPolicy3D<BouncebackBC<VS3>, G3>);

} // namespace lbm::bcs::detail