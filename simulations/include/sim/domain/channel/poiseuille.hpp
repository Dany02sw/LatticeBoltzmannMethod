#pragma once

#include <cstddef>
#include <utility>
#include <concepts>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/bcs/static/halfway_bounceback.hpp>
#include <lbm/bcs/static/periodic.hpp>

#include <sim/domain/channel/static_channel_factories.hpp>


namespace sim::domain::channel {

    template <lbm::velocity::VelocitySet VS, lbm::grid::Layout<VS::D> L, std::size_t WallAxisIdx, typename... LayoutArgs>
        requires std::constructible_from<L, LayoutArgs...>
    [[nodiscard]] auto makePoiseuilleDomain(LayoutArgs&&... layout_args) {
        static_assert(VS::D >= 2, "Poiseuille flow is only defined for D >= 2!");
        return makeStaticChannelDomain<VS, L, WallAxisIdx, lbm::bcs::Periodic<VS, L>, lbm::bcs::HalfwayBounceback<VS, L>>(
            std::forward<LayoutArgs>(layout_args)...
        );
    }

} // namespace sim::domain::channel