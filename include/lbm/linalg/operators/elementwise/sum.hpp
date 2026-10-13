#pragma once

#include <type_traits>
#include <cstddef>
#include <array>

#include <lbm/linalg/detail/type_check.hpp>

namespace lbm::linalg {
    
    template <std::size_t N, typename A, typename B>
        requires detail::ArithmeticPair<A, B>
    [[nodiscard]] constexpr std::array<std::common_type_t<A,B>, N> operator+(const std::array<A, N>& a, const std::array<B, N>& b){
        std::array<std::common_type_t<A,B>, N> result{};
        for(std::size_t i = 0; i < N; ++i)
            result[i] = a[i] + b[i];
            
        return result;
    }


    template <std::size_t N, typename A, typename B>
        requires detail::ArithmeticPair<A, B>
    [[nodiscard]] constexpr std::array<A, N>& operator+=(std::array<A, N>& a, const std::array<B, N>& b){
        for(std::size_t i = 0; i < N; ++i)
            a[i] = static_cast<A>(a[i] + b[i]);
        return a;
    }

} // namespace lbm::linalg