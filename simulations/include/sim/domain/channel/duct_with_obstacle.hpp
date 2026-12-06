#pragma once

#include <cstddef>
#include <utility>

#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/bcs/concepts.hpp>
#include <lbm/bcs/static/halfway_bounceback.hpp>
#include <lbm/bcs/static/periodic.hpp>
#include <lbm/bcs/solid/attach_solid_bounceback.hpp>
#include <lbm/bcs/solid/solid_region.hpp>
#include <lbm/domain/domain.hpp>

#include <sim/domain/channel/static_channel_factory.hpp>

namespace sim::domain::channel {

    template <
        lbm::velocity::VelocitySet VS, lbm::grid::Layout<VS::D> L, std::size_t FlowAxisIdx,
        lbm::bcs::MaskPredicate<VS::D> ObstaclePredicate, typename... LayoutArgs
    >
        requires std::constructible_from<L, LayoutArgs...>
    [[nodiscard]] auto makeDuctWithObstacleDomain(ObstaclePredicate&& solid_owns, LayoutArgs&&... layout_args) {
        static_assert(VS::D >= 2, "Cannot create a domain with an obstacle in dimension D < 2");
        auto [grid, duct_entries] = makeStaticChannelBcs<VS, L, FlowAxisIdx, lbm::bcs::HalfwayBounceback<VS, L>, lbm::bcs::Periodic<VS, L>>(
            std::forward<LayoutArgs>(layout_args)...
        );
        auto entries = lbm::bcs::attachSolidBounceback<VS, L>(std::move(duct_entries), solid_owns);
        auto static_bcs = lbm::bcs::makeStaticDomainBCs(std::move(entries));
        auto solid = lbm::bcs::makeSolidRegion(grid.layout().sizes(), std::forward<ObstaclePredicate>(solid_owns));
        return lbm::domain::Domain<VS, L>{std::move(grid), std::move(static_bcs), std::move(solid)};
    }

} // namespace sim::domain::channel