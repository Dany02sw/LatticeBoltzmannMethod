#pragma once

#include <tuple>
#include <utility>
#include <cstddef>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/bcs/concepts.hpp>
#include <lbm/bcs/static_domain_bcs.hpp>
#include <lbm/bcs/static/periodic.hpp>
#include <lbm/bcs/static/halfway_bounceback.hpp>

#include <sim/domain/axis_masks.hpp>
#include <sim/domain/box_masks.hpp>
#include <sim/domain/channel/concepts.hpp>

namespace sim::domain::channel {

    template <
        lbm::velocity::VelocitySet VS, lbm::grid::Layout<VS::D> L,
        std::size_t WallAxisIdx, std::size_t A,
        StaticChannelPolicy<VS, L> CommonPolicy,
        AxisMaskPredicate FPlus, AxisMaskPredicate FMinus
    >
    [[nodiscard]] auto makeChannelCommonPair(const BoxMasks<VS::D, FPlus, FMinus>& masks) noexcept {
        if constexpr (A == WallAxisIdx)
            return std::tuple<>{};
        else
            return makeSymmetricStaticPair<VS, L, CommonPolicy>(masks, A);
    }



    template <
        lbm::velocity::VelocitySet VS, lbm::grid::Layout<VS::D> L, std::size_t WallAxisIdx,
        lbm::bcs::StaticBC<VS, L> CommonPolicy, lbm::bcs::StaticBC<VS, L> AxisPolicy,
        AxisMaskPredicate FPlus, AxisMaskPredicate FMinus,
        std::size_t... Axis
    >
        requires StaticChannelPolicies<CommonPolicy, AxisPolicy, VS, L>
    [[nodiscard]] auto makeStaticChannelBcsImpl(
        const BoxMasks<VS::D, FPlus, FMinus>& masks, std::index_sequence<Axis...>
    ) noexcept {
        if constexpr (std::is_same_v<CommonPolicy, lbm::bcs::Periodic<VS, L>>) {
            return std::tuple_cat(
                makeSymmetricStaticPair<VS, L, AxisPolicy>(masks, WallAxisIdx),
                makeChannelCommonPair<VS, L, WallAxisIdx, CommonPolicy, Axis>(masks)...
            );
        } else {
            return std::tuple_cat(
                makeChannelCommonPair<VS, L, WallAxisIdx, CommonPolicy, Axis>(masks)..., 
                makeSymmetricStaticPair<VS, L, AxisPolicy>(masks, WallAxisIdx)
            );
        }
    }



    template <
        lbm::velocity::VelocitySet VS, lbm::grid::Layout<VS::D> L, std::size_t WallAxisIdx,
        lbm::bcs::StaticBC<VS, L> CommonPolicy, lbm::bcs::StaticBC<VS, L> AxisPolicy
    >
    [[nodiscard]] auto makeStaticChannelBcs(const lbm::Coords<VS::D>& sizes) noexcept {
        const auto masks = makeBoxMasks(sizes);
        auto entries = makeStaticChannelBcsImpl<VS, L, WallAxisIdx, CommonPolicy, AxisPolicy>(masks, std::make_index_sequence<VS::D>{});
        return lbm::bcs::makeStaticDomainBCs(std::move(entries));
    }

} // namespace sim::domain::channel