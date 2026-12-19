#pragma once

#include <cstddef>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>

#include <sim/domain/axis/axis_side.hpp>
#include <sim/domain/utils/hypercube_factory.hpp>
#include <sim/cases/detail/moving_wall_constant_velocity_factory.hpp>


namespace sim::cases::detail {

    template <
        lbm::velocity::VelocitySet VS, lbm::grid::Layout<VS::D> L, std::size_t WallAxis, typename DomainFactory,
        domain::axis::AxisSide MovingWallSide = domain::axis::AxisSide::Plus
    >
    [[nodiscard]] auto movingWallDomainBlock(lbm::Coord n, lbm::Real u_wall) {
        const auto sizes = domain::utils::makeHypercube<VS::D>(n);
        auto u_wall_fn   = detail::makeMovingWallConstantVelocity<VS, WallAxis>(u_wall);
        return DomainFactory::template make<VS, L, WallAxis, MovingWallSide>(u_wall_fn, sizes);
    }

} // namespace sim::cases::detail