#pragma once

#include <utility>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>

#include <lbm/grid/concepts.hpp>
#include <lbm/grid/streaming_link.hpp>
#include <lbm/grid/boundary_resolver_concept.hpp>
#include <lbm/grid/detail/compute_fluid_nodes.hpp>
#include <lbm/grid/detail/compute_streaming_links.hpp>

namespace lbm::grid {

    struct GridTopology {
        GridBuffer<Index>         fluid_nodes;
        GridBuffer<StreamingLink> streaming_links;
    };


    template <velocity::VelocitySet VS, Layout<VS::D> L, BoundaryResolver<VS, L> BR>
    [[nodiscard]] GridTopology computeGridTopology(
        const L& layout,
        const std::vector<Coords<VS::D>>& solid_nodes,
        const BR& boundary_resolver
    ) {
        const std::vector<bool>    is_solid        = detail::markSolidNodes(layout, solid_nodes);
        std::vector<Index>         fluid_nodes     = detail::buildFluidNodes(is_solid);
        std::vector<StreamingLink> streaming_links = detail::computeStreamingLinks<VS>(layout, fluid_nodes, is_solid, boundary_resolver);
        return {
            .fluid_nodes     = std::move(fluid_nodes),
            .streaming_links = std::move(streaming_links)
        };
    }

} // namespace lbm::grid