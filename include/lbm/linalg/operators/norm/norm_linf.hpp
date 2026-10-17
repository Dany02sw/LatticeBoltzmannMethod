#pragma once

#include <array>
#include <cstddef>
#include <span>

#include <lbm/linalg/detail/type_check.hpp>
#include <lbm/linalg/operators/transform_reduce.hpp>
#include <lbm/linalg/operators/unary/abs_op.hpp>
#include <lbm/linalg/operators/binary/max_op.hpp>

namespace lbm::linalg {

    template<detail::Arithmetic A, std::size_t N>
    [[nodiscard]] constexpr auto normLInf(std::span<const A, N> a) noexcept {
        return transformReduce<AbsOp, MaxOp>(a);
    }

    template<detail::Arithmetic A, std::size_t N>
    [[nodiscard]] constexpr auto normLInf(const std::array<A, N>& a) noexcept {
        return transformReduce<AbsOp, MaxOp>(a);
    }

} // namespace lbm::linalg