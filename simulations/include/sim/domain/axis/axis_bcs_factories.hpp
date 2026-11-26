#pragma once

#include <tuple>
#include <utility>

#include <lbm/bcs/concepts.hpp>
#include <lbm/bcs/static_domain_bcs.hpp>
#include <lbm/bcs/static/halfway_bounceback.hpp>
#include <lbm/bcs/dynamic/halfway_bounceback_with_momentum.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/grid/grid.hpp>
#include <lbm/velocity/concepts.hpp>

#include <sim/domain/utils/concepts.hpp>
#include <sim/domain/axis/all_axes_masks.hpp>
#include <sim/domain/axis/axis_side.hpp>
#include <sim/domain/axis/corner_mode_for_policy.hpp>


namespace sim::domain::axis {

    template <
        lbm::velocity::VelocitySet VS,
        lbm::grid::Layout<VS::D>   L,
        lbm::bcs::StaticBC<VS, L>  StaticPolicy,
        CornerMode Mode = cornerModeFor<StaticPolicy>(),
        AxisMaskPredicate          FPlus,
        AxisMaskPredicate          FMinus
    >
    [[nodiscard]] constexpr auto makeSymmetricStaticPair(
        const AllAxesMasks<VS::D, FPlus, FMinus>& masks, lbm::DimIndex axis
    ) noexcept {
        auto plus_owns  = masks.template plus<Mode>(axis);
        auto minus_owns = masks.template minus<Mode>(axis);
        return std::tuple{
            lbm::bcs::makeStaticEntry<VS, L, StaticPolicy>(std::move(plus_owns)),
            lbm::bcs::makeStaticEntry<VS, L, StaticPolicy>(std::move(minus_owns))
        };
    }



    template <
        AxisSide                   Side,
        lbm::velocity::VelocitySet VS,
        lbm::grid::Layout<VS::D>   L,
        AxisMaskPredicate          FPlus,
        AxisMaskPredicate          FMinus,
        lbm::bcs::StaticBC<VS, L>  StaticPolicy = lbm::bcs::HalfwayBounceback<VS, L>
    >
    [[nodiscard]] constexpr auto makeSideFixedWallEntry(
        const AllAxesMasks<VS::D, FPlus, FMinus>& masks, lbm::DimIndex axis
    ) noexcept {
        auto side_owns = makeSideOwns<Side>(masks, axis);
        return lbm::bcs::makeStaticEntry<VS, L, StaticPolicy>(std::move(side_owns));
    }



    template <
        AxisSide                          Side,
        lbm::velocity::VelocitySet        VS,
        lbm::grid::Layout<VS::D>          L,
        lbm::grid::GridPhysVectorField<VS::D> UWall,
        AxisMaskPredicate                 FPlus,
        AxisMaskPredicate                 FMinus
    >
    [[nodiscard]] auto makeSideMovingWallManager(
        const AllAxesMasks<VS::D, FPlus, FMinus>& masks, lbm::DimIndex axis,
        lbm::grid::Grid<VS, L>& grid, UWall u_wall
    ) {
        auto side_owns = makeSideOwns<Side>(masks, axis);
        return lbm::bcs::HalfwayBouncebackWithMomentum<VS, L, UWall>{grid, std::move(u_wall), std::move(side_owns)};
    }



    template <
        lbm::velocity::VelocitySet VS, lbm::grid::Layout<VS::D> L,
        std::size_t WallAxisIdx, std::size_t A,
        utils::PeriodicOrBounceback<VS, L> CommonPolicy,
        CornerMode Mode = cornerModeFor<CommonPolicy>(),
        AxisMaskPredicate FPlus, AxisMaskPredicate FMinus
    >
    [[nodiscard]] constexpr auto makeNonAxisPair(const AllAxesMasks<VS::D, FPlus, FMinus>& masks) noexcept {
        if constexpr (A == WallAxisIdx)
            return std::tuple<>{};
        else
            return makeSymmetricStaticPair<VS, L, CommonPolicy, Mode>(masks, A);
    }

    

    template <
        lbm::velocity::VelocitySet VS, lbm::grid::Layout<VS::D> L,
        utils::PeriodicOrBounceback<VS, L> CommonPolicy,
        AxisMaskPredicate FPlus, AxisMaskPredicate FMinus
    >
    [[nodiscard]] constexpr auto makeWallAxisComplementEntry(
        const AllAxesMasks<VS::D, FPlus, FMinus>& masks, lbm::DimIndex wall_axis
    ) noexcept {
        auto plus_wall  = masks.plus(wall_axis);
        auto minus_wall = masks.minus(wall_axis);
        auto owns = [plus_wall, minus_wall] (const lbm::Coords<VS::D>& raw_target) noexcept -> bool {
            return !plus_wall(raw_target) && !minus_wall(raw_target);
        };
        return lbm::bcs::makeStaticEntry<VS, L, CommonPolicy>(std::move(owns));
    }


} // namespace sim::domain::axis