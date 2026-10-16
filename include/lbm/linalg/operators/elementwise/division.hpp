#pragma once

#include <cstddef>
#include <array>
#include <span>

#include <lbm/linalg/operators/detail/concepts.hpp>
#include <lbm/linalg/operators/detail/policies/division_op.hpp>
#include <lbm/linalg/operators/elementwise/detail/elementwise_core.hpp>

namespace lbm::linalg {

    template <typename A, typename B, std::size_t N>
        requires detail::ElementwiseOperator<detail::DivisionOp, A, B>
    [[nodiscard]] constexpr auto operator/(std::span<const A, N> a, std::span<const B, N> b) noexcept {
        return detail::elementwiseCore<detail::DivisionOp>(a, b);
    }
    template <typename A, typename B, std::size_t N>
        requires detail::ElementwiseOperator<detail::DivisionOp, A, B>
    [[nodiscard]] constexpr auto operator/(const std::array<A, N>& a, const std::array<B, N>& b) noexcept {
        return detail::elementwiseCore<detail::DivisionOp>(a, b);
    }
    


    template <typename A, typename B, std::size_t N>
        requires detail::ElementwiseOperator<detail::DivisionOp, A, B>
    [[nodiscard]] constexpr auto operator/(std::span<const A, N> a, B b) noexcept {
        return detail::elementwiseCore<detail::DivisionOp>(a, b);
    }
    template <typename A, typename B, std::size_t N>
        requires detail::ElementwiseOperator<detail::DivisionOp, A, B>
    [[nodiscard]] constexpr auto operator/(const std::array<A, N>& a, B b) noexcept {
        return detail::elementwiseCore<detail::DivisionOp>(a, b);
    }



    template <typename A, typename B, std::size_t N>
        requires detail::ElementwiseOperator<detail::DivisionOp, A, B>
    [[nodiscard]] constexpr auto operator%(A a, std::span<const B, N> b) noexcept {
        return detail::elementwiseCore<detail::DivisionOp>(a, b);
    }
    template <typename A, typename B, std::size_t N>
        requires detail::ElementwiseOperator<detail::DivisionOp, A, B>
    [[nodiscard]] constexpr auto operator%(A a, const std::array<B, N>& b) noexcept {
        return detail::elementwiseCore<detail::DivisionOp>(a, b);
    }

} // namespace lbm::linalg