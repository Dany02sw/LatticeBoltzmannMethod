#pragma once

#include <tuple>

#include <lbm/types.hpp>
#include <lbm/bcs/concepts.hpp>
#include <lbm/bcs/static_domain_bcs.hpp>
#include <lbm/bcs/static/halfway_bounceback.hpp>
#include <lbm/bcs/dynamic/halfway_bounceback_with_momentum.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/grid/grid.hpp>
#include <lbm/velocity/concepts.hpp>

#include <sim/domain/box_masks.hpp>


namespace sim::domain {

    template <
        lbm::velocity::VelocitySet VS,
        lbm::grid::Layout<VS::D>   L,
        lbm::bcs::StaticBC<VS, L>  StaticPolicy,
        AxisMaskPredicate          FPlus,
        AxisMaskPredicate          FMinus
    >
    [[nodiscard]] auto makeSymmetricStaticPair(
        const BoxMasks<VS::D, FPlus, FMinus>& masks, lbm::DimIndex axis
    ) noexcept {
        auto plus_owns  = masks.plus(axis);
        auto minus_owns = masks.minus(axis);
        return std::tuple{
            lbm::bcs::StaticEntry<VS, L, StaticPolicy, decltype(plus_owns)>{plus_owns},
            lbm::bcs::StaticEntry<VS, L, StaticPolicy, decltype(minus_owns)>{minus_owns}
        };
    }

    
    enum class WallSide { Plus, Minus };

    [[nodiscard]] consteval WallSide opposite(WallSide side) noexcept {
        return side == WallSide::Plus ? WallSide::Minus : WallSide::Plus;
    }

    template <WallSide Side, lbm::Dim D, AxisMaskPredicate FPlus, AxisMaskPredicate FMinus>
    [[nodiscard]] auto makeSideOwns(const BoxMasks<D, FPlus, FMinus>& masks, lbm::DimIndex axis) noexcept {
        if constexpr (Side == WallSide::Plus) return masks.plus(axis);
        else                                  return masks.minus(axis);
    }


    template <
        WallSide                   Side,
        lbm::velocity::VelocitySet VS,
        lbm::grid::Layout<VS::D>   L,
        AxisMaskPredicate          FPlus,
        AxisMaskPredicate          FMinus,
        lbm::bcs::StaticBC<VS, L>  StaticPolicy = lbm::bcs::HalfwayBounceback<VS, L>
    >
    [[nodiscard]] auto makeFixedWallEntry(
        const BoxMasks<VS::D, FPlus, FMinus>& masks, lbm::DimIndex axis
    ) noexcept {
        auto side_owns = makeSideOwns<Side>(masks, axis);
        return lbm::bcs::StaticEntry<VS, L, StaticPolicy, decltype(side_owns)>{side_owns};
    }



    template <
        WallSide                          Side,
        lbm::velocity::VelocitySet        VS,
        lbm::grid::Layout<VS::D>          L,
        lbm::grid::GridVectorField<VS::D> UWall,
        AxisMaskPredicate                 FPlus,
        AxisMaskPredicate                 FMinus
    >
    [[nodiscard]] auto makeMovingWallManager(
        const BoxMasks<VS::D, FPlus, FMinus>& masks, lbm::DimIndex axis,
        lbm::grid::Grid<VS, L>& grid, UWall u_wall
    ) noexcept {
        auto side_owns = makeSideOwns<Side>(masks, axis);
        return lbm::bcs::HalfwayBouncebackWithMomentum<VS, L, UWall>{grid, u_wall, side_owns};
    }

} // namespace sim::domain