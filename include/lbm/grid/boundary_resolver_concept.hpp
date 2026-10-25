#pragma once

#include <optional>

#include <lbm/types.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/grid/topology_context.hpp>
#include <lbm/grid/distr_indices.hpp>
#include <lbm/velocity/concepts.hpp>

namespace lbm::grid {
    
    template <typename BR, typename VS, typename L>
    concept BoundaryResolver = 
        velocity::VelocitySet<VS> &&
        Layout<L, VS::D>    &&
        requires (const BR& br, TopologyContext<VS, L> topology, PopIndex q, const Coords<VS::D>& raw_target) {
            { br.resolve(topology, q, raw_target) } noexcept -> std::same_as<std::optional<DistrIndices>>;
        };

} // namespace lbm::grid