#pragma once

#include <cstddef>
#include <array>

#include <lbm/types.hpp>

namespace sim::utils {

    template <lbm::Dim D, std::size_t... Axes>
    [[nodiscard]] consteval bool areDistinctAxes() noexcept {
        constexpr std::size_t n = sizeof...(Axes);
        constexpr std::array<std::size_t, n> axes{Axes...};
        for (std::size_t i = 0; i < n; ++i) {
            if (axes[i] >= D) return false;
            for (std::size_t j = i + 1; j < n; ++j)
                if (axes[i] == axes[j]) return false;
        }
        return true;
    }

} // namespace sim::utils