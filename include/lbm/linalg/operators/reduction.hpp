#pragma once

#include <cstddef>
#include <array>
#include <span>

#include <lbm/linalg/operators/detail/concepts.hpp>
#include <lbm/linalg/operators/transform_reduce.hpp>
#include <lbm/linalg/operators/unary/identity_op.hpp>

namespace lbm::linalg {

    template<typename Op, typename T, std::size_t N>
        requires detail::ReductionOperator<Op, T>
    [[nodiscard]] constexpr T reduction(std::span<const T, N> a) noexcept {
        return transformReduce<IdentityOp, Op>(a);
    }

    template<typename Op, typename T, std::size_t N>
        requires detail::ReductionOperator<Op, T>
    [[nodiscard]] constexpr T reduction(const std::array<T, N>& a) noexcept {
        return reduction<Op>(std::span<const T, N>(a));
    }

} // namespace lbm::linalg