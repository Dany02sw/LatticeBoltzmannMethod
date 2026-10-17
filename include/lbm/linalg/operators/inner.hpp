#pragma once

#include <array>
#include <cstddef>
#include <span>

#include <lbm/linalg/detail/type_check.hpp>
#include <lbm/linalg/operators/transform_reduce.hpp>

namespace lbm::linalg {

    template<typename A, typename B, std::size_t N>
        requires detail::ArithmeticPair<A, B>
    [[nodiscard]] constexpr std::common_type_t<A,B> inner(
        std::span<const A, N> a,
        std::span<const B, N> b
    ) noexcept {
        std::common_type_t<A,B> result{};
        for(std::size_t i = 0; i < N; ++i)
            result += a[i] * b[i];

        return result;
    }
    

    template<typename A, typename B, std::size_t N>
        requires detail::ArithmeticPair<A, B>
    [[nodiscard]] constexpr std::common_type_t<A,B> inner(
        const std::array<A,N>& a,
        const std::array<B,N>& b
    ) noexcept {
        return inner(std::span<const A, N>(a), std::span<const B, N>(b));
    }


    template<typename A, typename B, std::size_t N>
        requires detail::ArithmeticPair<A, B>
    [[nodiscard]] constexpr std::common_type_t<A,B> dot(
        const std::array<A,N>& a,
        const std::array<B,N>& b
    ) noexcept {
        return inner(a, b);
    }

} // namespace lbm::linalg