#pragma once

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>

namespace lbm::grid {
    
    template <velocity::VelocitySet VS, Dim D = VS::D>
    class BlockGrid;

} // namespace lbm::grid