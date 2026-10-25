#pragma once

#include <optional>

#include <lbm/types.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/grid/utils/is_in_bounds.hpp>
#include <lbm/grid/topology_context.hpp>
#include <lbm/grid/distr_indices.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/linalg/operators/elementwise/sum.hpp>

namespace lbm::grid {
    
    template <typename BR, typename VS, typename L>
    concept BoundaryResolver = 
        velocity::VelocitySet<VS> &&
        Layout<L, VS::D>    &&
        requires (const BR& br, TopologyContext<VS, L> topology, PopIndex q, const Coords<VS::D>& raw_target) {
            { br.resolve(topology, q, raw_target) } noexcept -> std::same_as<std::optional<DistrIndices>>;
        };


    struct StreamingLink {
        DistrIndices source;
        DistrIndices target;
    };


    template <velocity::VelocitySet VS>
    [[nodiscard]] constexpr Coords<VS::D> computeTargetCoords(const Coords<VS::D>& source_coords, PopIndex q) noexcept {
        using linalg::operator+;
        const Direction<VS::D>& c_q = VS::directions[q];
        return source_coords + c_q;
    }


    template <velocity::VelocitySet VS, Layout<VS::D> L, BoundaryResolver<VS, L> BR>
    [[nodiscard]] GridBuffer<StreamingLink> computeStreamingLinks(
        const L& layout,
        const std::vector<Index>& fluid_nodes,
        const BR& boundary_resolver
    ) {
        const Coords<VS::D>& sizes = layout.sizes();
        GridBuffer<StreamingLink> streaming_links;
        streaming_links.reserve(fluid_nodes.size() * VS::Q);

        for (const Index source_idx : fluid_nodes) {
            const Coords<VS::D> source_coords = layout.idxToCoords(source_idx);
            for (PopIndex q = 0; q < VS::Q; ++q) {
                const Coords<VS::D> raw_target_coords = computeTargetCoords<VS>(source_coords, q);
                const DistrIndices source{ .idx = source_idx, .q = q };
                if (isInBounds(raw_target_coords, sizes)) {
                    const Index target_idx = layout.nodeIndex(raw_target_coords);
                    const DistrIndices target{ .idx = target_idx, .q = q };
                    streaming_links.emplace_back(source, target);
                    continue;
                }
                const TopologyContext<VS, L> topology{
                    .coords   = source_coords,
                    .node_idx = source_idx,
                    .layout   = layout
                };
                const std::optional<DistrIndices> resolved_target = boundary_resolver.resolve(topology, q, raw_target_coords);
                if (resolved_target) {
                    const DistrIndices target{ .idx = resolved_target->idx, .q = resolved_target->q };
                    streaming_links.emplace_back(source, target);
                }
            }
        }
        return streaming_links;
    }

} // namespace lbm::grid