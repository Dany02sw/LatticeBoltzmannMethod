#pragma once

#include <tuple>
#include <utility>
#include <cstddef>
#include <concepts>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/bcs/concepts.hpp>
#include <lbm/bcs/everywhere.hpp>
#include <lbm/bcs/static_domain_bcs.hpp>
#include <lbm/bcs/static/periodic.hpp>
#include <lbm/bcs/static/halfway_bounceback.hpp>
#include <lbm/domain/domain.hpp>

#include <sim/domain/axis/axis_masks.hpp>
#include <sim/domain/axis/all_axes_masks.hpp>
#include <sim/domain/axis/axis_bcs_factories.hpp>
#include <sim/domain/channel/concepts.hpp>
#include <sim/domain/utils/grid_and_masks_factory.hpp>


namespace sim::domain::channel {

    template <
        lbm::velocity::VelocitySet VS, lbm::grid::Layout<VS::D> L, std::size_t WallAxis,
        lbm::bcs::StaticBC<VS, L> CommonPolicy, lbm::bcs::StaticBC<VS, L> AxisPolicy,
        axis::AxisMaskPredicate FPlus, axis::AxisMaskPredicate FMinus,
        std::size_t... Axis
    >
        requires StaticChannelPolicies<CommonPolicy, AxisPolicy, VS, L>
    [[nodiscard]] constexpr auto makeStaticChannelBcsImpl(
        const axis::AllAxesMasks<VS::D, FPlus, FMinus>& masks, std::index_sequence<Axis...>
    ) noexcept {
        if constexpr (std::is_same_v<CommonPolicy, lbm::bcs::Periodic<VS, L>>) {
            return std::tuple_cat(
                axis::makeSymmetricStaticPair<VS, L, AxisPolicy>(masks, WallAxis),
                axis::makeNonAxisPair<VS, L, WallAxis, Axis, CommonPolicy>(masks)...,
                std::tuple{lbm::bcs::makeStaticEntry<VS, L, lbm::bcs::Periodic<VS, L>>(lbm::bcs::Everywhere{})}
            );
        } else {
            return std::tuple_cat(
                axis::makeNonAxisPair<VS, L, WallAxis, Axis, CommonPolicy>(masks)..., 
                axis::makeSymmetricStaticPair<VS, L, AxisPolicy>(masks, WallAxis)
            );
        }
    }



    template <
        lbm::velocity::VelocitySet VS, lbm::grid::Layout<VS::D> L, std::size_t WallAxis,
        lbm::bcs::StaticBC<VS, L> CommonPolicy, lbm::bcs::StaticBC<VS, L> AxisPolicy,
        typename... LayoutArgs
    >
        requires std::constructible_from<L, LayoutArgs...>
    [[nodiscard]] auto makeStaticChannelBcs(LayoutArgs&&... layout_args) {
        auto [grid, masks] = utils::makeGridAndMasks<VS, L>(std::forward<LayoutArgs>(layout_args)...);
        auto entries       = makeStaticChannelBcsImpl<VS, L, WallAxis, CommonPolicy, AxisPolicy>(masks, std::make_index_sequence<VS::D>{});
        return std::pair{std::move(grid), std::move(entries)};
    }



    template <
        lbm::velocity::VelocitySet VS, lbm::grid::Layout<VS::D> L, std::size_t WallAxis,
        lbm::bcs::StaticBC<VS, L> CommonPolicy, lbm::bcs::StaticBC<VS, L> AxisPolicy,
        typename... LayoutArgs
    >
        requires std::constructible_from<L, LayoutArgs...>
    [[nodiscard]] auto makeStaticChannelDomain(LayoutArgs&&... layout_args) {
        auto [grid, entries] = makeStaticChannelBcs<VS, L, WallAxis, CommonPolicy, AxisPolicy>(std::forward<LayoutArgs>(layout_args)...);
        auto static_bcs = lbm::bcs::makeStaticDomainBCs(std::move(entries));
        return lbm::domain::Domain<VS, L>{std::move(grid), std::move(static_bcs)};
    }

} // namespace sim::domain::channel