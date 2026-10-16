#pragma once

#include <concepts>

#include <lbm/linalg/detail/type_check.hpp>

namespace lbm::linalg::detail {
    
    template <typename Op, typename A, typename B>
    concept ElementwiseOperator =
        ArithmeticPair<A, B> && 
        requires(A left, B right) {
            { Op::template apply<A, B>(left, right) } -> std::same_as<decltype(Op::apply(std::declval<A>(), std::declval<B>()))>;
        };
        

    template <typename Op, typename T>
    concept ReductionOperator =
        ElementwiseOperator<Op, T, T> &&
        requires {
            { Op::template identity<T>() } -> std::same_as<T>;
        };

} // namespace lbm::linalg::detail