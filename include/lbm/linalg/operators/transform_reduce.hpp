#pragma once

#include <cstddef>
#include <span>
#include <array>

#include <lbm/linalg/detail/type_check.hpp>
#include <lbm/linalg/operators/detail/concepts.hpp>

namespace lbm::linalg {

    template <typename TransformOp, typename CombineOp, detail::Arithmetic T, std::size_t N>
        requires detail::UnaryOperator<TransformOp, T> && detail::ReductionOperator<CombineOp, T>
    [[nodiscard]] constexpr T transformReduce(std::span<const T, N> a) noexcept {
        T result = CombineOp::template identity<T>();
        for (std::size_t i = 0; i < N; ++i)
            result = CombineOp::apply(result, TransformOp::apply(a[i]));
        return result;
    }


    template <typename TransformOp, typename CombineOp, detail::Arithmetic T, std::size_t N>
        requires detail::UnaryOperator<TransformOp, T> && detail::ReductionOperator<CombineOp, T>
    [[nodiscard]] constexpr T transformReduce(const std::array<T, N>& a) noexcept {
        return transformReduce<TransformOp, CombineOp>(std::span<const T, N>(a));
    }

} // namespace lbm::linalg