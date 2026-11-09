#pragma once

#include <cstddef>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/bcs/static/halfway_bounceback.hpp>
#include <lbm/bcs/static/periodic.hpp>

#include <sim/domain/channel/channel_pair_factories.hpp>


namespace sim::domain::channel {

    template <lbm::velocity::VelocitySet VS, lbm::grid::Layout<VS::D> L, std::size_t FlowAxisIdx>
    [[nodiscard]] auto makeDuctBcs(const lbm::Coords<VS::D>& sizes) noexcept {
        static_assert(VS::D == 3, "Duct flow is only defined for 3D problems!");
        return makeStaticChannelBcs<VS, L, FlowAxisIdx, lbm::bcs::HalfwayBounceback<VS, L>, lbm::bcs::Periodic<VS, L>>(sizes);
    }

} // namespace sim::domain::channel