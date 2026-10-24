#pragma once

#include <lbm/types.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/grid/utils/is_in_bounds.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/linalg/operators/elementwise/sum.hpp>

namespace lbm::grid::detail {

    struct StreamingLink {
        Index target_idx;
        Index source_idx;
        PopIndex q;
    };


    template <velocity::VelocitySet VS, Layout<VS::D> L>
    [[nodiscard]] constexpr Coords<VS::D> computeTargetCoords(const L& layout, Index idx, PopIndex q) noexcept {
        using linalg::operator+;
        const Direction<VS::D>& c_q            = VS::directions[q];
        const Coords<VS::D>     current_coords = layout.idxToCoords(idx);
        return current_coords + c_q;
    }


    template <velocity::VelocitySet VS, Layout<VS::D> L>
    [[nodiscard]] GridBuffer<StreamingLink> computeStreamingLinks(const L& layout, const std::vector<Index>& fluid_nodes) {
        const Coords<VS::D>& sizes = layout.sizes();
        GridBuffer<StreamingLink> streaming_links;
        streaming_links.reserve(layout.gridVolume());
        for (const Index source_idx : fluid_nodes) {
            for (PopIndex q = 0; q < VS::Q; ++q) {
                const Coords<VS::D> target_coords = computeTargetCoords<VS>(layout, source_idx, q);
                if (isInBounds(target_coords, sizes)) {
                    const Index target_idx = layout.nodeIndex(target_coords);
                    streaming_links.emplace_back(target_idx, source_idx, q);
                }
            }
        }
        return streaming_links;
    }

} // namespace lbm::grid::detail