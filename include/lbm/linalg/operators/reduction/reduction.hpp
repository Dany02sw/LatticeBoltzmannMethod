#pragma once

#include <cstddef>
#include <array>
#include <span>

#include <lbm/linalg/operators/detail/concepts.hpp>

namespace lbm::linalg {

    template<typename Op, typename T, std::size_t N>
        requires detail::ReductionOperator<Op, T>
    [[nodiscard]] constexpr T reduction(std::span<const T, N> a) noexcept {
        T result = Op::template identity<T>();
        for (std::size_t i = 0; i < N; ++i)
            result = Op::apply(result, a[i]);
        return result;
    }

    template<typename Op, typename T, std::size_t N>
        requires detail::ReductionOperator<Op, T>
    [[nodiscard]] constexpr T reduction(const std::array<T, N>& a) noexcept {
        return reduction<Op>(std::span<const T, N>(a));
    }

} // namespace lbm::linalg