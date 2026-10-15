#pragma once

#include <cstddef>
#include <array>

#include <lbm/linalg/detail/type_check.hpp>
#include <lbm/linalg/detail/type_traits.hpp>

namespace lbm::linalg {

    template <typename A, typename B, std::size_t N>
        requires detail::ArithmeticPair<A, B>
    [[nodiscard]] constexpr detail::array_result_t<A, B, N> operator*(
        const A& a,
        const std::array<B, N>& b
    ) noexcept {
        detail::array_result_t<A, B, N> result{};
        for(std::size_t i = 0; i < N; ++i)
            result[i] = a * b[i];
            
        return result;
    }


    template <typename A, typename B, std::size_t N>
        requires detail::ArithmeticPair<A, B>
    [[nodiscard]] constexpr detail::array_result_t<A, B, N> operator*(
        const std::array<A, N>& a,
        const B& b
    ) noexcept {
        return b * a;
    }

} // namespace lbm::linalg