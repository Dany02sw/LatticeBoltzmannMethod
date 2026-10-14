#pragma once

#include <cstddef>
#include <array>

#include <lbm/linalg/detail/type_check.hpp>

namespace lbm::linalg {
    
    template<std::size_t N, typename A>
        requires detail::Arithmetic<A>
    [[nodiscard]] constexpr A reductionProduct(const std::array<A,N>& a) noexcept {
        A result = A(1);
        for (std::size_t i = 0; i < N; ++i)
            result *= a[i];

        return result;
    }

} // namespace lbm::linalg