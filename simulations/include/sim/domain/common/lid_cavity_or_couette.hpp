#pragma once

#include <cstddef>
#include <concepts>
#include <utility>

#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/grid/grid.hpp>
#include <lbm/bcs/static_domain_bcs.hpp>
#include <lbm/domain/domain.hpp>


#include <sim/domain/utils/concepts.hpp>
#include <sim/domain/utils/grid_and_masks_factory.hpp>
#include <sim/domain/axis/all_axes_masks.hpp>
#include <sim/domain/axis/axis_bcs_factories.hpp>
#include <sim/domain/axis/axis_side.hpp>
#include <sim/domain/common/loo_static_box_bcs.hpp>


namespace sim::domain::common {

    template <
        lbm::velocity::VelocitySet VS, lbm::grid::Layout<VS::D> L,
        std::size_t WallAxisIdx, axis::AxisSide MovingSide,
        utils::PeriodicOrBounceback<VS, L> CommonPolicy,
        lbm::grid::GridPhysVectorField<VS::D> UWall,
        typename... LayoutArgs
    >
        requires std::constructible_from<L, LayoutArgs...>
    [[nodiscard]] auto makeLidCavityOrCouetteDomain(UWall u_wall, LayoutArgs&&... layout_args) {
        auto [grid, masks] = utils::makeGridAndMasks<VS, L>(std::forward<LayoutArgs>(layout_args)...);

        auto static_entries = makeLooBoxStaticDomainBcsImpl<VS, L, WallAxisIdx, MovingSide, CommonPolicy>(
            masks, std::make_index_sequence<VS::D>{}
        );
        auto static_bcs = lbm::bcs::makeStaticDomainBCs(std::move(static_entries));

        auto moving_wall_factory = [masks = std::move(masks), u_wall = std::move(u_wall)] (lbm::grid::Grid<VS, L>& grid) {
            return axis::makeSideMovingWallManager<MovingSide>(masks, WallAxisIdx, grid, u_wall);
        }; 
        return lbm::domain::Domain{std::move(grid), std::move(moving_wall_factory), std::move(static_bcs)};
    }

} // namespace sim::domain::common