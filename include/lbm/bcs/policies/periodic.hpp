#pragma once

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/bcs/detail/bcs_input.hpp>
#include <lbm/linalg/operators/elementwise/sum.hpp>
#include <lbm/linalg/operators/elementwise/subtraction.hpp>
#include <lbm/linalg/operators/elementwise/mod.hpp>

namespace lbm::bcs {
    
    template <velocity::VelocitySet VS, grid::Layout<VS::D> L>
    struct PeriodicBC {
        public:
            [[nodiscard]] Real operator()(detail::NodeContext<VS, L> node_context, PopIndex q) const noexcept {
                const Coords<VS::D> target     = oppositeTarget(node_context.coords, VS::directions[q], node_context.layout.sizes());
                const Index         target_idx = node_context.layout.nodeIndex(target);
                return node_context.populations.f(target_idx, q);
            }

            
        private:
            [[nodiscard]] static Coords<VS::D> oppositeTarget(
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