#pragma once

#include <concepts>
#include <utility>

#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>

#include <sim/domain/common/full_periodic_domain.hpp>


namespace sim::domain::axis {

    template <lbm::velocity::VelocitySet VS, lbm::grid::Layout<VS::D> L, typename... LayoutArgs>
        requires std::constructible_from<L, LayoutArgs...>
    [[nodiscard]] auto makeAcousticWaveDomain(LayoutArgs&&... layout_args) {
        static_assert(VS::D == 1, "Acoustic wave decay problem is only defined for D = 1!");
        return common::makeFullPeriodicDomain<VS, L>(std::forward<LayoutArgs>(layout_args)...);
    }

} // namespace sim::domain::axis