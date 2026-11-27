#pragma once

#include <utility>

#include <tbx/linalg/operators/elementwise/product.hpp>
#include <tbx/linalg/operators/elementwise/sum.hpp>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>

#include <lbm/grid/concepts.hpp>
#include <lbm/grid/distr_indices.hpp>
#include <lbm/grid/streaming_link.hpp>
#include <lbm/grid/topology_context.hpp>
#include <lbm/grid/utils/for_each_coord.hpp>
#include <lbm/grid/detail/compute_raw_target_coords.hpp>

#include <lbm/bcs/detail/bounceback_core.hpp>
#include <lbm/bcs/detail/concepts.hpp>
#include <lbm/bcs/dynamic/detail/wall_link.hpp>


namespace lbm::bcs::detail {

    template <velocity::VelocitySet VS, grid::Layout<VS::D> L, MaskPredicate<VS::D> Predicate>
    [[nodiscard]] GridBuffer<WallLink<VS::D>> collectBouncebackLinks(const L& layout, Predicate&& owns_raw_target) {
        GridBuffer<WallLink<VS::D>> links;
        constexpr Real one_half = Real(0.5);
        grid::forEachCoord(
            layout.sizes(),
            [&](const Coords<VS::D>& coords) {
                using tbx::linalg::operator*;
                using tbx::linalg::operator+;
                const Index node_idx = layout.nodeIndex(coords);
                for (PopIndex q = 0; q < VS::Q; ++q) {
                    const Coords<VS::D> raw_target = grid::detail::computeRawTargetCoords<VS>(coords, q);
                    if (owns_raw_target(raw_target)) {
                        const grid::TopologyContext<VS, L> topology{.coords = coords, .node_idx = node_idx, .layout = layout};
                        grid::DistrIndices  source_indices{ .idx = node_idx, .q = q };
                        grid::DistrIndices  target_indices = BouncebackCore<VS, L>::revertAt(topology, q);
                        grid::StreamingLink streaming_link{ .source = std::move(source_indices), .target = std::move(target_indices) };
                        Field<VS::D>        wall_coords = coords + one_half * VS::c[q];
                        WallLink<VS::D>     wall_link{ .indices = std::move(streaming_link), .wall_coords = std::move(wall_coords) };
                        links.push_back(std::move(wall_link));
                    }
                }
            }
        );
        return links;
    }

} // namespace lbm::bcs::detail