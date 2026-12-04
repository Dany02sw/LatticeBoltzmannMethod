#pragma once

#include <utility>
#include <concepts>

#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>

#include <sim/domain/common/full_periodic_domain.hpp>

namespace sim::domain::box {

    template <lbm::velocity::VelocitySet VS, lbm::grid::Layout<VS::D> L, typename... LayoutArgs>
        requires std::constructible_from<L, LayoutArgs...>
    [[nodiscard]] auto makeTaylorGreenVortexDomain(LayoutArgs&&... layout_args) {
        static_assert(VS::D >= 2, "Taylor-Green Vortex problem is only defined for D >= 2!");
        return common::makeFullPeriodicDomain<VS, L>(std::forward<LayoutArgs>(layout_args)...);
    }

} // namespace sim::domain::box