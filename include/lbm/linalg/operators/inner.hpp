#pragma once

#include <array>
#include <cstddef>

#include <lbm/linalg/matrix.hpp>
#include <lbm/linalg/detail/type_check.hpp>

namespace lbm::linalg {
    
    template<std::size_t N, typename A, typename B>
        requires detail::ArithmeticPair<A, B>
    [[nodiscard]] constexpr std::common_type_t<A,B> inner(const std::array<A,N>& a, const std::array<B,N>& b){
        std::common_type_t<A,B> result{};
        for(std::size_t i = 0; i < N; ++i)
            result += a[i]*b[i];

        return result;
    }


    // --- wrappper to keep physical name ---
    template<std::size_t N, typename A, typename B>
        requires detail::ArithmeticPair<A, B>
    [[nodiscard]] constexpr std::common_type_t<A,B> dot(const std::array<A,N>& a, const std::array<B,N>& b){
        return inner(a, b);
    }


    template<typename A, typename B, std::size_t R, std::size_t C>
        requires detail::ArithmeticPair<A, B>
    [[nodiscard]] constexpr std::common_type_t<A,B> inner(const Matrix<A, R, C>& a, const Matrix<B, R, C>& b){
        std::common_type_t<A,B> result{};
        for(std::size_t i = 0; i < R; ++i)
            for(std::size_t j = 0; j < C; ++j)
                result += a(i,j)*b(i,j);

        return result;
    }

    // --- wrapper to keep physiical name ---
    template<typename A, typename B, std::size_t R, std::size_t C>
        requires detail::ArithmeticPair<A, B>
    [[nodiscard]] constexpr std::common_type_t<A,B> doubleContraction(const Matrix<A, R, C>& a, const Matrix<B, R, C>& b){
        return inner(a, b);
    }

} // namespace lbm::linalg