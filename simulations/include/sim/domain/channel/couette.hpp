#pragma once

#include <cstddef>
#include <concepts>
#include <utility>

#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/bcs/static/periodic.hpp>

#include <sim/domain/common/lid_cavity_or_couette.hpp>
#include <sim/domain/axis/axis_side.hpp>


namespace sim::domain::channel {

    template <
        lbm::velocity::VelocitySet VS, lbm::grid::Layout<VS::D> L,
        std::size_t WallAxisIdx, axis::AxisSide MovingWallSide,
        lbm::grid::GridPhysVectorField<VS::D> UWall,
        typename... LayoutArgs
    >
        requires std::constructible_from<L, LayoutArgs...>
    [[nodiscard]] auto makeCouetteDomain(UWall u_wall, LayoutArgs&&... layout_args) {
        static_assert(VS::D >= 2, "Couette flow is only defined for D >= 2!");
        return common::makeLidCavityOrCouetteDomain<VS, L, WallAxisIdx, MovingWallSide, lbm::bcs::Periodic<VS, L>>(
            std::move(u_wall), std::forward<LayoutArgs>(layout_args)...
        );
    }

} // namespace sim::domain::channel