#pragma once

#include <cstddef>
#include <array>

#include <lbm/linalg/detail/type_check.hpp>
#include <lbm/linalg/detail/type_traits.hpp>

namespace lbm::linalg {
    
    template <typename A, typename B, std::size_t N>
        requires detail::ArithmeticPair<A, B>
    [[nodiscard]] constexpr detail::array_result_t<A, B, N> operator+(
        const std::array<A, N>& a,
        const std::array<B, N>& b
    ) noexcept {
        detail::array_result_t<A, B, N> result{};
        for(std::size_t i = 0; i < N; ++i)
            result[i] = a[i] + b[i];
            
        return result;
    }


    template <typename A, typename B, std::size_t N>
        requires detail::ArithmeticPair<A, B>
    [[nodiscard]] constexpr std::array<A, N>& operator+=(
        std::array<A, N>& a,
        const std::array<B, N>& b
    ) noexcept {
        for(std::size_t i = 0; i < N; ++i)
            a[i] = static_cast<A>(a[i] + b[i]);
        return a;
    }

} // namespace lbm::linalg