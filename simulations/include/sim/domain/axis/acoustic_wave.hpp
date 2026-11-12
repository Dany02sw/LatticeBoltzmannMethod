#pragma once

#include <concepts>
#include <utility>

#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/bcs/static/periodic.hpp>
#include <lbm/bcs/static_domain_bcs.hpp>
#include <lbm/domain/domain.hpp>

#include <sim/domain/axis/axis_bcs_factories.hpp>
#include <sim/domain/utils/grid_and_masks_factory.hpp>


namespace sim::domain::axis {

    template <lbm::velocity::VelocitySet VS, lbm::grid::Layout<VS::D> L, typename... LayoutArgs>
        requires std::constructible_from<L, LayoutArgs...>
    [[nodiscard]] auto makeAcousticWaveDomain(LayoutArgs&&... layout_args) {
        static_assert(VS::D == 1, "Acoustic wave decay problem is only defined for D = 1!");
        auto [grid, masks]    = utils::makeGridAndMasks<VS, L>(std::forward<LayoutArgs>(layout_args)...);
        auto periodic_entries = makeSymmetricStaticPair<VS, L, lbm::bcs::Periodic<VS, L>>(masks, lbm::DimIndex(0));
        auto periodic_bcs     = lbm::bcs::makeStaticDomainBCs(std::move(periodic_entries));
        return lbm::domain::Domain<VS, L>{std::move(grid), std::move(periodic_bcs)};
    }

} // namespace sim::domain::axis