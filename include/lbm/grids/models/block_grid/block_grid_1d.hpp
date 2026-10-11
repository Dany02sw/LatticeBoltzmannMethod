#pragma once

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grids/models/block_grid/block_grid_fwd.hpp>

namespace lbm::grid {

    template<velocity::VelocitySet1D VS>
    class BlockGrid<VS, 1> {
        static_assert(sizeof(VS) == 0, "BlockGrid<1,Q> is not supported, use CartesianGrid<1,Q> instead");
    }; 

} // namespace lbm::grid