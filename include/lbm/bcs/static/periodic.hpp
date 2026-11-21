#pragma once

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/grid/topology_context.hpp>
#include <lbm/grid/distr_indices.hpp>
#include <lbm/linalg/operators/elementwise/sum.hpp>
#include <lbm/linalg/operators/elementwise/subtraction.hpp>
#include <lbm/linalg/operators/elementwise/mod.hpp>
#include <lbm/bcs/target_kind.hpp>

namespace lbm::bcs {
    
    template <velocity::VelocitySet VS, grid::Layout<VS::D> L>
    struct Periodic {
        public:
     
            static constexpr TargetKind target_kind_ = TargetKind::Translating;

            [[nodiscard]] static constexpr grid::DistrIndices targetIndices(
                grid::TopologyContext<VS, L> topology_context,
                PopIndex q,
                const Coords<VS::D>& raw_target
            ) noexcept {
                const Coords<VS::D> target     = wrap(raw_target, topology_context.layout.sizes());
                const Index         target_idx = topology_context.layout.nodeIndex(target);
                return {
                    .idx = target_idx,
                    .q   = q
                };
            }

            
        private:
            [[nodiscard]] static constexpr Coords<VS::D> wrap(
                const Coords<VS::D>& coords,
                const Coords<VS::D>& sizes
            ) noexcept {
                using linalg::operator+;
                using linalg::operator%;
                return (coords + sizes) % sizes;
            }
            
    };
    
} // namespace lbm::bcs