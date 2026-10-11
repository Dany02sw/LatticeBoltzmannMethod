#pragma once

#include <type_traits>
#include <cstddef>
#include <array>

#include <lbm/linalg/detail/type_check.hpp>
#include <lbm/linalg/detail/type_traits.hpp>

namespace lbm::linalg {
    
    // --- sum ---
    template <std::size_t N, typename A, typename B>
        requires detail::ArithmeticPair<A, B>
    [[nodiscard]] constexpr std::array<std::common_type_t<A,B>, N> operator+(const std::array<A, N>& a, const std::array<B, N>& b){
        std::array<std::common_type_t<A,B>, N> result{};
        for(std::size_t i = 0; i < N; ++i)
            result[i] = a[i] + b[i];
            
        return result;
    }


    // -- subtraction ---
    template <std::size_t N, typename A, typename B>
        requires detail::ArithmeticPair<A, B>
    [[nodiscard]] constexpr std::array<std::common_type_t<A,B>, N> operator-(const std::array<A, N>& a, const std::array<B, N>& b){
        std::array<std::common_type_t<A,B>, N> result{};
        for(std::size_t i = 0; i < N; ++i)
            result[i] = a[i] - b[i];
            
        return result;
    }


    // --- elementwise product ---
    template<std::size_t N, typename A, typename B>
        requires detail::ArithmeticPair<A, B>
    [[nodiscard]] constexpr std::array<std::common_type_t<A,B>, N> operator*(const std::array<A,N>& a, const std::array<B,N>& b){
        std::array<std::common_type_t<A,B>, N> result{};
        for(std::size_t i = 0; i < N; ++i)
            result[i] = a[i]*b[i];

        return result;
    }


    // --- scalar * array ---
    template <std::size_t N, typename A, typename B>
        requires detail::ArithmeticPair<A, B>
    [[nodiscard]] constexpr std::array<std::common_type_t<A,B>, N> operator*(const A& a, const std::array<B, N>& b){
        std::array<std::common_type_t<A,B>, N> result{};
        for(std::size_t i = 0; i < N; ++i)
            result[i] = a * b[i];
            
        return result;
    }


    // --- wrapper for array * scalar ---
    template <std::size_t N, typename A, typename B>
        requires detail::ArithmeticPair<A, B>
    [[nodiscard]] constexpr std::array<std::common_type_t<A,B>, N> operator*(const std::array<A, N>& a, const B& b){
        return b * a;
    }


    // --- array / scalar ---
    template <std::size_t N, typename A, typename B>
        requires detail::ArithmeticPair<A, B>
    [[nodiscard]] constexpr std::array<detail::division_comm_t<A,B>, N> operator/(const std::array<A, N>& a, const B& b){
        using result_t = detail::division_comm_t<A,B>;
        std::array<result_t, N> result{};
        for(std::size_t i = 0; i < N; ++i)
            result[i] = static_cast<result_t>(a[i]) / b;

        return result;
    }


    // --- in-place sum ---
    template <std::size_t N, typename A, typename B>
        requires detail::ArithmeticPair<A, B>
    [[nodiscard]] constexpr std::array<A, N>& operator+=(std::array<A, N>& a, const std::array<B, N>& b){
        for(std::size_t i = 0; i < N; ++i)
            a[i] = static_cast<A>(a[i] + b[i]);
        return a;
    }
    

    // --- in-place division by scalar ---
    template <std::size_t N, typename A, typename B>
        requires detail::ArithmeticPair<A, B>
    [[nodiscard]] constexpr std::array<A, N>& operator/=(std::array<A, N>& a, const B& b){
        for(std::size_t i = 0; i < N; ++i)
            a[i] = static_cast<A>(a[i] / b);
        return a;
    }

} // namespace lbm::linalg