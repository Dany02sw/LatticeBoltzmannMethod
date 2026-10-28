#pragma once

#include <lbm/types.hpp>

#include <lbm/grid/concepts.hpp>
#include <lbm/grid/fields/populations_buffer.hpp>

#include <lbm/bcs/dynamic/detail/wall_link.hpp>
#include <lbm/moments/compute_density.hpp>
#include <lbm/linalg/operators/inner.hpp>

#include <lbm/velocity/hermite_constants.hpp>
#include <lbm/velocity/concepts.hpp>

namespace lbm::bcs::detail {

    template <velocity::VelocitySet VS, grid::GridVectorField<VS::D> UWall>
    [[nodiscard]] Real wallCorrection(
        const grid::PopulationsBuffer<VS::Q>& populations,
        const WallLink<VS::D>& link,
        const UWall& u_wall
    ) noexcept {
        using k = velocity::HermiteConstants<VS>;
        constexpr Real two_over_cs2 = Real(2) * k::one_over_cs2;
        const Real              rho = moments::computeDensity<VS>(populations, link.indices.target.idx);
        const Direction<VS::D>& c_q = VS::directions[link.indices.target.q];
        const Field<VS::D>      u_w = u_wall(link.wall_coords);
        return two_over_cs2 * VS::weights[link.indices.target.q] * rho * linalg::inner(c_q, u_w);
    }

} // namespace lbm::bcs::detail