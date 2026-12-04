#pragma once

#include <utility>
#include <concepts>
#include <tuple>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/bcs/static/periodic.hpp>
#include <lbm/bcs/static_domain_bcs.hpp>
#include <lbm/bcs/everywhere.hpp>
#include <lbm/domain/domain.hpp>


namespace sim::domain::common {

    template <lbm::velocity::VelocitySet VS, lbm::grid::Layout<VS::D> L, typename... LayoutArgs>
        requires std::constructible_from<L, LayoutArgs...>
    [[nodiscard]] auto makeFullPeriodicDomain(LayoutArgs&&... layout_args) {
        lbm::grid::Grid<VS, L> grid{std::forward<LayoutArgs>(layout_args)...};
        auto periodic_entry = lbm::bcs::makeStaticEntry<VS, L, lbm::bcs::Periodic<VS, L>>(lbm::bcs::Everywhere{});
        auto static_bcs     = lbm::bcs::makeStaticDomainBCs(std::make_tuple(std::move(periodic_entry)));
        return lbm::domain::Domain<VS, L>{std::move(grid), std::move(static_bcs)};
    }

} // namespace sim::domain::common