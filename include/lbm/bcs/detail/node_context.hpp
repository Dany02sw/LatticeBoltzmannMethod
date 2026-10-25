#pragma once

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/grid/fields/populations_buffer.hpp>
#include <lbm/grid/topology_context.hpp>

namespace lbm::bcs::detail {

    template <velocity::VelocitySet VS, grid::Layout<VS::D> L>
    struct NodeContext {
        const grid::TopologyContext<VS, L>    topology;
        const grid::PopulationsBuffer<VS::Q>& populations;
    };

} // namespace lbm::bcs::detail