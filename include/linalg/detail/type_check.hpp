#pragma once

#include <type_traits>

namespace lbm::linalg::detail {

    template<typename A>
    concept Arithmetic = std::is_arithmetic_v<A>; 

    template<typename A, typename B>
    concept ArithmeticPair = std::is_arithmetic_v<A> && std::is_arithmetic_v<B>; 

} // namespace lbm::linalg::detail