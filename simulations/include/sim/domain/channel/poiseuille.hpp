#pragma once

#include <cstddef>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/bcs/static/halfway_bounceback.hpp>
#include <lbm/bcs/static/periodic.hpp>

#include <sim/domain/channel/channel_pair_factories.hpp>


namespace sim::domain::channel {

    template <lbm::velocity::VelocitySet VS, lbm::grid::Layout<VS::D> L, std::size_t WallAxisIdx>
    [[nodiscard]] auto makePoiseuilleBcs(const lbm::Coords<VS::D>& sizes) noexcept {
        return makeStaticChannelBcs<VS, L, WallAxisIdx, lbm::bcs::Periodic<VS, L>, lbm::bcs::HalfwayBounceback<VS, L>>(sizes);
    }

} // namespace sim::domain::channel