#pragma once

#include "lbm/grid/fields/populations_buffer.hpp"
#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/layout/concepts.hpp>

namespace lbm::bcs::detail {

    template <velocity::VelocitySet VS, grid::Layout<VS::D> L>
    struct NodeContext {
        const Coords<VS::D>& coords;
        const Index node_idx;
        const grid::PopulationsBuffer<VS::Q>& populations;
        const L& layout;
    };

} // namespace lbm::bcs::detail