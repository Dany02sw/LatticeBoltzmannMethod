#pragma once

#include <cstddef>
#include <utility>
#include <concepts>

#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/bcs/static/halfway_bounceback.hpp>

#include <sim/domain/common/lid_cavity_or_couette.hpp>
#include <sim/domain/axis/axis_side.hpp>


namespace sim::domain::box {

    template <
        lbm::velocity::VelocitySet VS, lbm::grid::Layout<VS::D> L,
        std::size_t WallAxisIdx, axis::AxisSide MovingSide,
        lbm::grid::GridPhysVectorField<VS::D> UWall,
        typename... LayoutArgs
    >
        requires std::constructible_from<L, LayoutArgs...>
    [[nodiscard]] auto makeLidCavityDomain(
        UWall u_wall, LayoutArgs&&... layout_args
    ) noexcept {
        static_assert(VS::D >= 2, "Lid Cavity problem is only defined for D >= 2!");
        return common::makeLidCavityOrCouetteDomain<VS, L, WallAxisIdx, MovingSide, lbm::bcs::HalfwayBounceback<VS, L>>(
            std::move(u_wall), std::forward<LayoutArgs>(layout_args)...
        );
    }

} // namespace sim::domain::box