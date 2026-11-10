#pragma once

#include <cstddef>

#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/bcs/static/periodic.hpp>

#include <sim/domain/lid_cavity_or_couette.hpp>
#include <sim/domain/axis_side.hpp>


namespace sim::domain::channel {

    template <
        lbm::velocity::VelocitySet VS, lbm::grid::Layout<VS::D> L,
        std::size_t WallAxisIdx, AxisSide MovingWallSide,
        lbm::grid::GridVectorField<VS::D> UWall
    >
    [[nodiscard]] auto makeCouetteBcs(
        lbm::grid::Grid<VS, L>& grid, UWall u_wall
    ) noexcept {
        return makeLidCavityOrCouetteBcs<VS, L, WallAxisIdx, MovingWallSide, lbm::bcs::Periodic<VS, L>>(grid, u_wall);
    }

} // namespace sim::domain::channel