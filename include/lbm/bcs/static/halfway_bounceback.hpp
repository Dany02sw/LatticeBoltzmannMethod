#pragma once

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/grid/topology_context.hpp>
#include <lbm/grid/distr_indices.hpp>
#include <lbm/bcs/target_kind.hpp>
#include <lbm/bcs/detail/bounceback_core.hpp>


namespace lbm::bcs {
    
    template <velocity::VelocitySet VS, grid::Layout<VS::D> L>
    struct HalfwayBounceback {

        static constexpr TargetKind target_kind_ = TargetKind::Local;

        [[nodiscard]] static constexpr grid::DistrIndices targetIndices(
            grid::TopologyContext<VS, L> topology_context,
            PopIndex q,
            const Coords<VS::D>&
        ) noexcept {
            return detail::BouncebackCore<VS, L>::revertAt(topology_context, q);
        }
    };
    
} // namespace lbm::bcs