#pragma once

#include <cstddef>
#include <algorithm>
#include <array>

namespace lbm::velocity::detail {

    template <typename T, std::size_t... Ns>
    consteval auto concatenate(const std::array<T, Ns>&... arrays) {
        constexpr std::size_t N = (Ns + ...);
        std::size_t offset = 0;
        std::array<T, N> result;
        ((std::copy(arrays.begin(), arrays.end(), result.begin() + offset), offset += Ns), ...);
        return result;
    }

} // namespace lbm::velocity::detail