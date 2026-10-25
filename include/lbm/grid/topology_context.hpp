#pragma once

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>


namespace lbm::grid {

    template <velocity::VelocitySet VS, Layout<VS::D> L>
    struct TopologyContext {
        const Coords<VS::D>& coords;
        const Index          node_idx;
        const L&             layout;
    };

} // namespace lbm::grid