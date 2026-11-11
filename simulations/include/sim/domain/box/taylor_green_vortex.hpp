#pragma once

#include <tuple>
#include <utility>
#include <cstddef>
#include <concepts>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/bcs/static/periodic.hpp>
#include <lbm/bcs/static_domain_bcs.hpp>
#include <lbm/grid/grid.hpp>
#include <lbm/domain/domain.hpp>

#include <sim/domain/axis/all_axes_masks.hpp>
#include <sim/domain/axis/axis_bcs_factories.hpp>
#include <sim/domain/axis/axis_masks.hpp>
#include <sim/domain/utils/grid_and_masks_factory.hpp>


namespace sim::domain::box {

    template <
        lbm::velocity::VelocitySet VS, lbm::grid::Layout<VS::D> L,
        axis::AxisMaskPredicate FPlus, axis::AxisMaskPredicate FMinus,
        std::size_t... Axis
    >
    [[nodiscard]] auto makeTaylorGreenVortexBcsImpl(
        const axis::AllAxesMasks<VS::D, FPlus, FMinus>& masks, std::index_sequence<Axis...>
    ) noexcept {
        return std::tuple_cat(axis::makeSymmetricStaticPair<VS, L, lbm::bcs::Periodic<VS, L>>(masks, Axis)...);
    }


    template <lbm::velocity::VelocitySet VS, lbm::grid::Layout<VS::D> L, typename... LayoutArgs>
        requires std::constructible_from<L, LayoutArgs...>
    [[nodiscard]] auto makeTaylorGreenVortexDomain(LayoutArgs&&... layout_args) {
        static_assert(VS::D >= 2, "Taylor-Green Vortex problem is only defined for D >= 2!");
        auto [grid, masks] = utils::makeGridAndMasks<VS, L>(std::forward<LayoutArgs>(layout_args)...);
        auto entries       = makeTaylorGreenVortexBcsImpl<VS, L>(masks, std::make_index_sequence<VS::D>{});
        auto static_bcs    = lbm::bcs::makeStaticDomainBCs(std::move(entries));
        return lbm::domain::Domain<VS, L>{std::move(grid), std::move(static_bcs)};
    }

} // namespace sim::domain::box