#pragma once

#include <ranges>

#include <lbm/types.hpp>

namespace lbm::grid {

    [[nodiscard]] inline auto gridIndexRange(GridVolume grid_volume) noexcept {
        return std::views::iota(Index(0), Index(grid_volume));
    }

    template <typename V>
    [[nodiscard]] auto gridIndexRange(const GridBuffer<V>& grid_field) noexcept {
        return gridIndexRange(GridVolume(grid_field.size()));
    }

} // namespace lbm::grid