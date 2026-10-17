#pragma once

#include <array>
#include <cstddef>
#include <span>

#include <lbm/linalg/detail/type_traits.hpp>
#include <lbm/linalg/operators/detail/concepts.hpp>
#include <lbm/linalg/operators/transform_reduce.hpp>
#include <lbm/linalg/operators/binary/product_op.hpp>
#include <lbm/linalg/operators/binary/sum_op.hpp>

namespace lbm::linalg {

    template<typename A, typename B, std::size_t N>
    [[nodiscard]] constexpr auto inner(std::span<const A, N> a, std::span<const B, N> b) noexcept {
        return transformReduce<ProductOp, SumOp>(a, b);
    }
    

    template<typename A, typename B, std::size_t N>
    [[nodiscard]] constexpr auto inner(const std::array<A,N>& a, const std::array<B,N>& b) noexcept {
        return transformReduce<ProductOp, SumOp>(a, b);
    }


    template<typename A, typename B, std::size_t N>
    [[nodiscard]] constexpr auto dot(const std::array<A,N>& a, const std::array<B,N>& b) noexcept {
        return transformReduce<ProductOp, SumOp>(a, b);
    }

} // namespace lbm::linalg