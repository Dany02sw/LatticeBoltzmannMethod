#pragma once

#include <cstddef>
#include <utility>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>

#include <sim/domain/axis/axis_side.hpp>
#include <sim/domain/box/lid_cavity.hpp>
#include <sim/cases/detail/moving_wall_domain_block.hpp>


namespace sim::cases::detail {

    struct LidCavityDomainFactory {
        template <
            lbm::velocity::VelocitySet VS, lbm::grid::Layout<VS::D> L,
            std::size_t WallAxis, domain::axis::AxisSide MovingWallSide
        >
        [[nodiscard]] static auto make(auto u_wall_fn, const auto& sizes) {
            return domain::box::makeLidCavityDomain<VS, L, WallAxis, MovingWallSide>(std::move(u_wall_fn), sizes);
        }
    };

    template <
        lbm::velocity::VelocitySet VS, lbm::grid::Layout<VS::D> L, std::size_t WallAxis,
        domain::axis::AxisSide MovingWallSide = domain::axis::AxisSide::Plus
    >
    [[nodiscard]] auto lidCavityDomainBlock(lbm::Coord n, lbm::Real u_wall) {
        return movingWallDomainBlock<VS, L, WallAxis, LidCavityDomainFactory, MovingWallSide>(n, u_wall);
    }

} // namespace sim::cases::detail