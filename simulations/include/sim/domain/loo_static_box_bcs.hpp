#pragma once

#include <cstddef>
#include <tuple>
#include <utility>

#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>

#include <sim/domain/box_masks.hpp>
#include <sim/domain/axis_bcs_factories.hpp>
#include <sim/domain/channel/channel_pair_factories.hpp>


namespace sim::domain {

    template <
        lbm::velocity::VelocitySet VS, lbm::grid::Layout<VS::D> L,
        std::size_t MovingFixedAxis, WallSide MovingSide,
        channel::StaticChannelPolicy<VS, L> CommonPolicy,
        AxisMaskPredicate FPlus, AxisMaskPredicate FMinus,
        std::size_t... Axis
    >
    [[nodiscard]] auto makeLooBoxStaticDomainBcsImpl(
        const BoxMasks<VS::D, FPlus, FMinus>& masks, std::index_sequence<Axis...>
    ) noexcept {
        return std::tuple_cat(
            std::tuple{makeFixedWallEntry<opposite(MovingSide), VS, L>(masks, MovingFixedAxis)},
            channel::makeChannelCommonPair<VS, L, MovingFixedAxis, Axis, CommonPolicy>(masks)...
        );
    }

} // namespace sim::domain