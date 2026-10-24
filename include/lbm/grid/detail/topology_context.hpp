#pragma once

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>


namespace lbm::grid::detail {

    template <velocity::VelocitySet VS, Layout<VS::D> L>
    struct TopologyContext {
        const Coords<VS::D>& coords;
        const Index          node_idx;
        const L&             layout;
    };


    struct DistrIndices {
        Index    idx;
        PopIndex q;
    };

} // namespace lbm::grid::detail