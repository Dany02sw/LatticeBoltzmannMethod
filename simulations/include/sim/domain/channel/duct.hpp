#pragma once

#include <cstddef>
#include <concepts>
#include <utility>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/bcs/static/halfway_bounceback.hpp>
#include <lbm/bcs/static/periodic.hpp>

#include <sim/domain/channel/static_channel_factories.hpp>


namespace sim::domain::channel {

    template <lbm::velocity::VelocitySet VS, lbm::grid::Layout<VS::D> L, std::size_t FlowAxisIdx, typename... LayoutArgs>
        requires std::constructible_from<L, LayoutArgs...>
    [[nodiscard]] auto makeDuctDomain(LayoutArgs&&... layout_args) {
        static_assert(VS::D == 3, "Duct flow is only defined for 3D problems!");
        return makeStaticChannelDomain<VS, L, FlowAxisIdx, lbm::bcs::HalfwayBounceback<VS, L>, lbm::bcs::Periodic<VS, L>>(
            std::forward<LayoutArgs>(layout_args)...
        );
    }

} // namespace sim::domain::channel