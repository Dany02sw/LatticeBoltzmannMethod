#pragma once

#include <cstddef>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/grid/grid.hpp>
#include <lbm/bcs/predicate_combinators.hpp>
#include <lbm/bcs/solid/attach_solid_bounceback.hpp>
#include <lbm/bcs/solid/solid_region.hpp>
#include <lbm/domain/domain.hpp>

#include <sim/domain/axis/axis_bcs_factories.hpp>
#include <sim/domain/utils/norm_ball_mask.hpp>
#include <sim/utils/cross_section_center.hpp>


namespace sim::domain::pipe {

    template <lbm::velocity::VelocitySet VS, lbm::grid::Layout<VS::D> L, std::size_t FlowAxis>
    [[nodiscard]] auto makeHagenPoiseuilleDomain(lbm::Coord radius, lbm::Coord length) {
        static_assert(VS::D == 3, "Hagen-Poiseuille flow is only defined for 3D problems!");

        lbm::Coords<VS::D> sizes;
        for (lbm::Dim d = 0; d < VS::D; ++d)
            sizes[d] = (d == FlowAxis) ? length : (2*radius + 1);

        lbm::grid::Grid<VS, L> grid{sizes};

        const lbm::Coords<VS::D> center = sim::utils::crossSectionCenter<VS::D, FlowAxis>(radius);
        auto cylinder = utils::Cylinder<VS::D, FlowAxis>{center, radius};

        auto flow_mask  = sim::domain::axis::makeAxisMasks(sizes[FlowAxis]);
        auto lift = [](auto raw_pred) {
            return [raw_pred](const lbm::Coords<VS::D>& t) noexcept { return raw_pred(t[FlowAxis]); };
        };

        auto axis_oob       = lbm::bcs::makeOr<VS::D>(lift(flow_mask.plus), lift(flow_mask.minus));
        auto periodic_owns  = lbm::bcs::makeAnd<VS::D>(axis_oob, cylinder);
        auto periodic_entry = lbm::bcs::makeStaticEntry<VS, L, lbm::bcs::Periodic<VS, L>>(std::move(periodic_owns));

        auto not_cylinder = lbm::bcs::makeNot<VS::D>(cylinder);
        auto entries = lbm::bcs::attachSolidBounceback<VS, L>(
            std::tuple{std::move(periodic_entry)},
            not_cylinder
        );
        auto static_bcs = lbm::bcs::makeStaticDomainBCs(std::move(entries));

        auto solid = lbm::bcs::makeSolidRegion(sizes, std::move(not_cylinder));

        return lbm::domain::Domain<VS, L>{std::move(grid), std::move(static_bcs), std::move(solid)};
    }

} // namespace sim::domain::pipe