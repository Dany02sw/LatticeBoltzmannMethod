#pragma once

#include <type_traits>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/bcs/static/periodic.hpp>
#include <lbm/bcs/static/halfway_bounceback.hpp>


namespace sim::domain::utils {

    template <typename Policy, typename VS, typename L>
    concept PeriodicOrBounceback =
        lbm::velocity::VelocitySet<VS> &&
        lbm::grid::Layout<L, VS::D> && (
            std::is_same_v<Policy, lbm::bcs::Periodic<VS, L>> ||
            std::is_same_v<Policy, lbm::bcs::HalfwayBounceback<VS, L>>
        );

} // namespace sim::domain::utils