#pragma once

#include <array>
#include <type_traits>

namespace lbm::linalg {
    
    template <std::size_t N, typename A, typename B>
        requires std::is_arithmetic_v<A> && std::is_arithmetic_v<B>
    constexpr std::array<std::common_type_t<A,B>, N> operator*(const A& a, const std::array<B, N>& b){
        std::array<std::common_type_t<A,B>, N> result;
        for(std::size_t i = 0; i < N; ++i)
            result[i] = a * b[i];
            
        return result;
    }

    template <std::size_t N, typename A, typename B>
        requires std::is_arithmetic_v<A> && std::is_arithmetic_v<B>
    constexpr std::array<std::common_type_t<A,B>, N> operator*(const std::array<A, N>& a, const B& b){
        return b*a;
    }

    template <std::size_t N, typename A, typename B>
        requires std::is_arithmetic_v<A> && std::is_arithmetic_v<B>
    constexpr std::array<std::common_type_t<A,B,float>, N> operator/(const std::array<A, N>& a, const B& b){
        using result_t = std::common_type_t<A, B, float>;
        std::array<result_t, N> result;
        for(std::size_t i = 0; i < N; ++i)
            result[i] = static_cast<result_t>(a[i]) / b;

        return result;
    }

} // namespace lbm::linalg