#pragma once

#include <cstddef>
#include <concepts>
#include <utility>

#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/grid/grid.hpp>
#include <lbm/bcs/static_domain_bcs.hpp>
#include <lbm/domain/domain.hpp>

#include <sim/domain/box_masks.hpp>
#include <sim/domain/concepts.hpp>
#include <sim/domain/axis_bcs_factories.hpp>
#include <sim/domain/loo_static_box_bcs.hpp>
#include <sim/domain/axis_side.hpp>


namespace sim::domain {

    template <
        lbm::velocity::VelocitySet VS, lbm::grid::Layout<VS::D> L,
        std::size_t WallAxisIdx, AxisSide MovingSide,
        PeriodicOrBounceback<VS, L> CommonPolicy,
        lbm::grid::GridVectorField<VS::D> UWall,
        typename... LayoutArgs
    >
        requires std::constructible_from<L, LayoutArgs...>
    [[nodiscard]] auto makeLidCavityOrCouetteDomain(UWall u_wall, LayoutArgs&&... layout_args) {
        lbm::grid::Grid<VS, L> grid{std::forward<LayoutArgs>(layout_args)...};
        const auto masks = makeBoxMasks(grid.layout().sizes());

        auto static_entries = makeLooBoxStaticDomainBcsImpl<VS, L, WallAxisIdx, MovingSide, CommonPolicy>(
            masks, std::make_index_sequence<VS::D>{}
        );
        auto static_bcs = lbm::bcs::makeStaticDomainBCs(std::move(static_entries));

        auto moving_wall_factory = [masks, u_wall = std::move(u_wall)] (lbm::grid::Grid<VS, L>& grid) {
            return makeSideMovingWallManager<MovingSide>(masks, WallAxisIdx, grid, u_wall);
        }; 
        return lbm::domain::Domain{std::move(grid), std::move(moving_wall_factory), std::move(static_bcs)};
    }

} // namespace sim::domain