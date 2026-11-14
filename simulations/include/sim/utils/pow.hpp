#pragma once

#include <cstddef>
#include <sim/utils/productory.hpp>

namespace sim::utils {

    template <std::size_t N, typename T>
    [[nodiscard]] constexpr T pow(const T base) noexcept {
        return productory<N, T>([base](std::size_t) { return base; });
    }

} // namespace sim::utils