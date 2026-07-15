#pragma once

#include <type_traits>
#include <cstddef>
#include <array>

namespace lbm::linalg {
    
    template <std::size_t N, typename A, typename B>
        requires std::is_arithmetic_v<A> && std::is_arithmetic_v<B>
    constexpr std::array<std::common_type_t<A,B>, N> operator+(const std::array<A, N>& a, const std::array<B, N>& b){
        std::array<std::common_type_t<A,B>, N> result;
        for(std::size_t i = 0; i < N; ++i)
            result[i] = a[i] + b[i];
            
        return result;
    }

    template <std::size_t N, typename A, typename B>
        requires std::is_arithmetic_v<A> && std::is_arithmetic_v<B>
    constexpr std::array<std::common_type_t<A,B>, N> operator-(const std::array<A, N>& a, const std::array<B, N>& b){
        std::array<std::common_type_t<A,B>, N> result;
        for(std::size_t i = 0; i < N; ++i)
            result[i] = a[i] - b[i];
            
        return result;
    }

} // namespace lbm::linalg