#pragma once

#include <type_traits>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/bcs/concepts.hpp>
#include <lbm/bcs/static/periodic.hpp>
#include <lbm/bcs/static/halfway_bounceback.hpp>


namespace sim::domain::channel {

    template <typename Policy, typename VS, typename L>
    concept StaticChannelPolicy =
        lbm::velocity::VelocitySet<VS> &&
        lbm::grid::Layout<L, VS::D> && (
            std::is_same_v<Policy, lbm::bcs::Periodic<VS, L>> ||
            std::is_same_v<Policy, lbm::bcs::HalfwayBounceback<VS, L>>
        );

    template <typename CommonPolicy, typename AxisPolicy, typename VS, typename L>
    concept StaticChannelPolicies = 
        lbm::velocity::VelocitySet<VS> &&
        lbm::grid::Layout<L, VS::D> && (
            (
                std::is_same_v<CommonPolicy, lbm::bcs::Periodic<VS, L>> &&
                std::is_same_v<AxisPolicy,   lbm::bcs::HalfwayBounceback<VS, L>>
            ) || (
                std::is_same_v<CommonPolicy, lbm::bcs::HalfwayBounceback<VS, L>> &&
                std::is_same_v<AxisPolicy,   lbm::bcs::Periodic<VS, L>>
            )
        );

} // namespace sim::domain::channel