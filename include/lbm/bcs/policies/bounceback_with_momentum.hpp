#pragma once

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/velocity/hermite_constants.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/bcs/detail/node_context.hpp>
#include <lbm/bcs/detail/solid_boundary_tag.hpp>
#include <lbm/bcs/policies/bounceback.hpp>
#include <lbm/moments/compute_density.hpp>
#include <lbm/linalg/operators/inner.hpp>


namespace lbm::bcs {
    
    template <velocity::VelocitySet VS, grid::Layout<VS::D> L, grid::GridVectorField<VS::D> UWall>
    struct BouncebackWithMomentumBC : public detail::SolidBoundaryTag {
        public:
            explicit BouncebackWithMomentumBC(UWall u_wall) noexcept :
                u_wall_{u_wall} {} 

            [[nodiscard]] Real operator()(detail::NodeContext<VS, L> node_context, PopIndex q) const noexcept {
                return bounceback_(node_context, q) + wallCorrection(node_context, q);
            }


        private:
            const BouncebackBC<VS, L> bounceback_;
            const UWall               u_wall_;

            using k = velocity::HermiteConstants<VS>;

            [[nodiscard]] Real wallCorrection(detail::NodeContext<VS, L> node_context, PopIndex q) const noexcept {
                constexpr Real two = Real(2);
                const Real              rho = moments::computeDensity<VS>(node_context.populations, node_context.topology.node_idx);
                const Direction<VS::D>& c_q = VS::directions[q];
                const Field<VS::D>      u_w = u_wall_(node_context.topology.coords);
                return k::one_over_cs2 * two * VS::weights[q] * rho * linalg::inner(c_q, u_w);
            }
    };
    
} // namespace lbm::bcs