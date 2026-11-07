#pragma once

#include <cstddef>

namespace sim::utils {

    template <std::size_t N, typename T>
    [[nodiscard]] constexpr T pow(const T base) noexcept {
        if constexpr (N == 0) {
            return T{1};
        } else {
            T result = base;
            for (std::size_t i = 1; i < N; ++i)
                result *= base;
            return result;
        }
    }

} // namespace sim::utils