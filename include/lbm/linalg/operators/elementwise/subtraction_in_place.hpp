#pragma once

#include <cstddef>
#include <array>
#include <span>

#include <lbm/linalg/operators/detail/concepts.hpp>
#include <lbm/linalg/operators/detail/policies/subtraction_op.hpp>
#include <lbm/linalg/operators/elementwise/detail/elementwise_in_place_core.hpp>

namespace lbm::linalg {

    template <typename A, typename B, std::size_t N>
        requires detail::ElementwiseOperator<detail::SubtractionOp, A, B>
    constexpr void operator-=(std::span<A, N> a, std::span<const B, N> b) noexcept {
        return detail::elementwiseInPlaceCore<detail::SubtractionOp>(a, b);
    }
    template <typename A, typename B, std::size_t N>
        requires detail::ElementwiseOperator<detail::SubtractionOp, A, B>
    constexpr void operator-=(std::array<A, N>& a, const std::array<B, N>& b) noexcept {
        return detail::elementwiseInPlaceCore<detail::SubtractionOp>(a, b);
    }

    
    
    template <typename A, typename B, std::size_t N>
        requires detail::ElementwiseOperator<detail::SubtractionOp, A, B>
    constexpr void operator-=(std::span<A, N> a, B b) noexcept {
        return detail::elementwiseInPlaceCore<detail::SubtractionOp>(a, b);
    }
    template <typename A, typename B, std::size_t N>
        requires detail::ElementwiseOperator<detail::SubtractionOp, A, B>
    constexpr void operator-=(std::array<A, N>& a, B b) noexcept {
        return detail::elementwiseInPlaceCore<detail::SubtractionOp>(a, b);
    }

} // namespace lbm::linalg