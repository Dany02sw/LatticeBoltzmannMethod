#pragma once

#include <lbm/velocity/velocity.hpp>
#include <lbm/grid/grid.hpp>
#include <lbm/collision/concepts.hpp>

#include <lbm/collision/operators/operators.hpp>

namespace lbm::collision::detail {

    using VS1 = velocity::D1Q3;
    using G1  = grid::CartesianGrid<VS1>;

    using VS2 = velocity::D2Q5;
    using G2  = grid::CartesianGrid<VS2>;

    using VS3 = velocity::D3Q15;
    using G3  = grid::BlockGrid<VS3>;
    
    static_assert(CollisionOperator<BGKOperator<VS1>, VS1, G1>);
    static_assert(CollisionOperator<TRTOperator<VS1>, VS1, G1>);

    static_assert(CollisionOperator<BGKOperator<VS2>, VS2, G2>);
    static_assert(CollisionOperator<TRTOperator<VS2>, VS2, G2>);

    static_assert(CollisionOperator<BGKOperator<VS3>, VS3, G3>);
    static_assert(CollisionOperator<TRTOperator<VS3>, VS3, G3>);

} // namespace lbm::collision::detail