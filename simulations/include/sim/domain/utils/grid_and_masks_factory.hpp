#pragma once

#include <utility>
#include <concepts>

#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/grid/grid.hpp>

#include <sim/domain/axis/all_axes_masks.hpp>


namespace sim::domain::utils {

    template <lbm::velocity::VelocitySet VS, lbm::grid::Layout<VS::D> L, typename... LayoutArgs>
        requires std::constructible_from<L, LayoutArgs...>
    [[nodiscard]] auto makeGridAndMasks(LayoutArgs&&... layout_args) {
        lbm::grid::Grid<VS, L> grid{std::forward<LayoutArgs>(layout_args)...};
        auto masks = axis::makeAllAxesMasks(grid.layout().sizes());
        return std::pair{std::move(grid), std::move(masks)};
    }

} // namespace sim::domain::utils