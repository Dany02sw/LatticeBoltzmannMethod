#pragma once

#include <tuple>
#include <utility>
#include <cstddef>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/bcs/static/periodic.hpp>
#include <lbm/bcs/static_domain_bcs.hpp>

#include <sim/domain/axis_bcs_factories.hpp>
#include <sim/domain/box_masks.hpp>
#include <sim/domain/axis_masks.hpp>


namespace sim::domain::box {

    template <
        lbm::velocity::VelocitySet VS, lbm::grid::Layout<VS::D> L,
        AxisMaskPredicate FPlus, AxisMaskPredicate FMinus,
        std::size_t... Axis
    >
    [[nodiscard]] auto makeTaylorGreenVortexBcsImpl(
        const BoxMasks<VS::D, FPlus, FMinus>& masks, std::index_sequence<Axis...>
    ) noexcept {
        return std::tuple_cat(makeSymmetricStaticPair<VS, L, lbm::bcs::Periodic<VS, L>>(masks, Axis)...);
    }


    template <lbm::velocity::VelocitySet VS, lbm::grid::Layout<VS::D> L>
    [[nodiscard]] auto makeTaylorGreenVortexBcs(const lbm::Coords<VS::D>& sizes) noexcept {
        const auto masks   = makeBoxMasks(sizes);
        const auto entries = makeTaylorGreenVortexBcsImpl<VS, L>(masks, std::make_index_sequence<VS::D>{});
        return lbm::bcs::makeStaticDomainBCs(std::move(entries));
    }

} // namespace sim::domain::box