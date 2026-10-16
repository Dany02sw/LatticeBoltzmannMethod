#pragma once

#include <type_traits>

namespace lbm::linalg::detail {

    template<typename A>
    concept Arithmetic = std::is_arithmetic_v<A>; 

    template<typename A, typename B>
    concept ArithmeticPair = Arithmetic<A> && Arithmetic<B>;

} // namespace lbm::linalg::detail