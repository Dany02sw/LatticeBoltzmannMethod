#pragma once

#include <tbx/linalg/operators/inner.hpp>
#include <tbx/linalg/operators/elementwise/product.hpp>

#include <lbm/types.hpp>

#include <lbm/grid/concepts.hpp>
#include <lbm/grid/fields/macro_state_buffer.hpp>

#include <lbm/bcs/dynamic/detail/wall_link.hpp>

#include <lbm/velocity/hermite_constants.hpp>
#include <lbm/velocity/concepts.hpp>

namespace lbm::bcs::detail {

    template <velocity::VelocitySet VS, grid::GridPhysVectorField<VS::D> UWall>
    [[nodiscard]] Real wallCorrection(
        const grid::MacroStateBuffer<VS::D>& macro_state,
        const WallLink<VS::D>& link,
        const UWall& u_wall
    ) noexcept {
        using HC = velocity::HermiteConstants<VS>;
        using tbx::linalg::operator*;
        constexpr WeightsSet<VS::Q> two_w_over_cs2{Real(2) * HC::one_over_cs2 * VS::w};
        const Real              rho = macro_state.densityField(link.indices.target.idx);
        const Direction<VS::D>& c_q = VS::c[link.indices.target.q];
        const Field<VS::D>      u_w = u_wall(link.wall_coords);
        return two_w_over_cs2[link.indices.target.q] * rho * tbx::linalg::inner(c_q, u_w);
    }

} // namespace lbm::bcs::detail