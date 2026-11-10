#pragma once

#include <cstddef>

#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/bcs/static_domain_bcs.hpp>

#include <sim/domain/box_masks.hpp>
#include <sim/domain/concepts.hpp>
#include <sim/domain/axis_bcs_factories.hpp>
#include <sim/domain/loo_static_box_bcs.hpp>
#include <sim/domain/mixed_domain_bcs.hpp>
#include <sim/domain/axis_side.hpp>


namespace sim::domain {

    template <
        lbm::velocity::VelocitySet VS, lbm::grid::Layout<VS::D> L,
        std::size_t WallAxisIdx, AxisSide MovingSide,
        PeriodicOrBounceback<VS, L> CommonPolicy,
        lbm::grid::GridVectorField<VS::D> UWall
    >
    [[nodiscard]] auto makeLidCavityOrCouetteBcs(
        lbm::grid::Grid<VS, L>& grid, UWall u_wall
    ) noexcept {
        const auto masks = makeBoxMasks(grid.layout().sizes());

        auto static_entries = makeLooBoxStaticDomainBcsImpl<VS, L, WallAxisIdx, MovingSide, CommonPolicy>(
            masks, std::make_index_sequence<VS::D>{}
        );
        auto static_bcs = lbm::bcs::makeStaticDomainBCs(std::move(static_entries));

        auto moving_wall = makeSideMovingWallManager<MovingSide>(masks, WallAxisIdx, grid, u_wall);
        return MixedDomainBCs{std::move(static_bcs), std::move(moving_wall)};
    }

} // namespace sim::domain