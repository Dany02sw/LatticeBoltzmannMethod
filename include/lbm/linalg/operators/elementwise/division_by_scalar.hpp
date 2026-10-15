#pragma once

#include <cstddef>
#include <array>

#include <lbm/linalg/detail/type_check.hpp>
#include <lbm/linalg/detail/type_traits.hpp>

namespace lbm::linalg {

    template <typename A, typename B, std::size_t N>
        requires detail::ArithmeticPair<A, B>
    [[nodiscard]] constexpr std::array<detail::division_comm_t<A,B>, N> operator/(
        const std::array<A, N>& a,
        const B& b
    ) noexcept {
        using result_t = detail::division_comm_t<A,B>;
        std::array<result_t, N> result{};
        for(std::size_t i = 0; i < N; ++i)
            result[i] = static_cast<result_t>(a[i]) / b;

        return result;
    }


    template <typename A, typename B, std::size_t N>
        requires detail::ArithmeticPair<A, B>
    [[nodiscard]] constexpr std::array<A, N>& operator/=(std::array<A, N>& a, const B& b) noexcept {
        for(std::size_t i = 0; i < N; ++i)
            a[i] = static_cast<A>(a[i] / b);
        return a;
    }

} // namespace lbm::linalg