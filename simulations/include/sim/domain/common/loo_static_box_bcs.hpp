#pragma once

#include <cstddef>
#include <tuple>
#include <utility>

#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>

#include <sim/domain/axis/all_axes_masks.hpp>
#include <sim/domain/axis/axis_bcs_factories.hpp>
#include <sim/domain/axis/axis_side.hpp>
#include <sim/domain/utils/concepts.hpp>


namespace sim::domain::common {

    template <
        lbm::velocity::VelocitySet VS, lbm::grid::Layout<VS::D> L,
        std::size_t MovingFixedAxis, axis::AxisSide MovingSide,
        utils::PeriodicOrBounceback<VS, L> CommonPolicy,
        axis::AxisMaskPredicate FPlus, axis::AxisMaskPredicate FMinus,
        std::size_t... Axis
    >
    [[nodiscard]] constexpr auto makeLooBoxStaticDomainBcsImpl(
        const axis::AllAxesMasks<VS::D, FPlus, FMinus>& masks, std::index_sequence<Axis...>
    ) noexcept {
        return std::tuple_cat(
            std::tuple{axis::makeSideFixedWallEntry<opposite(MovingSide), VS, L>(masks, MovingFixedAxis)},
            axis::makeNonAxisPair<VS, L, MovingFixedAxis, Axis, CommonPolicy, axis::CornerMode::Open>(masks)...,
            std::tuple{axis::makeWallAxisComplementEntry<VS, L, CommonPolicy>(masks, MovingFixedAxis)}
        );
    }

} // namespace sim::domain::common