#pragma once

#include <cstddef>
#include <tuple>
#include <utility>

#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>

#include <sim/domain/box_masks.hpp>
#include <sim/domain/axis/axis_bcs_factories.hpp>
#include <sim/domain/axis/axis_side.hpp>
#include <sim/domain/concepts.hpp>


namespace sim::domain {

    template <
        lbm::velocity::VelocitySet VS, lbm::grid::Layout<VS::D> L,
        std::size_t MovingFixedAxis, axis::AxisSide MovingSide,
        PeriodicOrBounceback<VS, L> CommonPolicy,
        axis::AxisMaskPredicate FPlus, axis::AxisMaskPredicate FMinus,
        std::size_t... Axis
    >
    [[nodiscard]] auto makeLooBoxStaticDomainBcsImpl(
        const BoxMasks<VS::D, FPlus, FMinus>& masks, std::index_sequence<Axis...>
    ) noexcept {
        return std::tuple_cat(
            std::tuple{makeSideFixedWallEntry<opposite(MovingSide), VS, L>(masks, MovingFixedAxis)},
            makeNonAxisPair<VS, L, MovingFixedAxis, Axis, CommonPolicy>(masks)...
        );
    }

} // namespace sim::domain