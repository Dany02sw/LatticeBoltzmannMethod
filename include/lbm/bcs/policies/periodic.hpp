#pragma once

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/bcs/detail/bcs_input.hpp>
#include <lbm/bcs/detail/foldable_bc.hpp>
#include <lbm/linalg/operators/elementwise/sum.hpp>
#include <lbm/linalg/operators/elementwise/subtraction.hpp>
#include <lbm/linalg/operators/elementwise/mod.hpp>

namespace lbm::bcs {
    
    template <velocity::VelocitySet VS, grid::Layout<VS::D> L>
    struct PeriodicBC : public detail::FoldableBC<VS, L, PeriodicBC<VS, L>> {
        public:
            [[nodiscard]] static constexpr detail::DistrIndices target(
                detail::TopologyContext<VS, L> topology_context,
                PopIndex q
            ) noexcept {
                const Coords<VS::D> target     = oppositeTarget(topology_context.coords, VS::directions[q], topology_context.layout.sizes());
                const Index         target_idx = topology_context.layout.nodeIndex(target);
                return {
                    .idx = target_idx,
                    .q   = q
                };
            }

            
        private:
            [[nodiscard]] static constexpr Coords<VS::D> oppositeTarget(
                const Coords<VS::D>& coords,
                const Direction<VS::D>& c_q,
                const Coords<VS::D>& sizes
            ) noexcept {
                using linalg::operator+;
                using linalg::operator-;
                using linalg::operator%;
                return (coords - c_q + sizes) % sizes;
            }
            
    };
    
} // namespace lbm::bcs