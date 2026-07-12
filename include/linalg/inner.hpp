#pragma once

#include <type_traits>
#include <array>
#include <cstddef>

#include <linalg/matrix.hpp>

namespace lbm::linalg {
    
    template<std::size_t N, typename A, typename B>
        requires std::is_arithmetic_v<A> && std::is_arithmetic_v<B>
    constexpr std::common_type_t<A,B,double> inner(const std::array<A,N>& a, const std::array<B,N>& b){
        std::common_type_t<A,B> result = 0.0;
        for(std::size_t i = 0; i < N; ++i)
            result += a[i]*b[i];

        return result;
    }


    template<std::size_t N, typename A, typename B>
        requires std::is_arithmetic_v<A> && std::is_arithmetic_v<B>
    constexpr std::common_type_t<A,B,double> dot(const std::array<A,N>& a, const std::array<B,N>& b){
        return inner(a, b);
    }


    template<typename A, typename B, std::size_t R, std::size_t C>
        requires std::is_arithmetic_v<A> && std::is_arithmetic_v<B>
    constexpr std::common_type_t<A,B,double> inner(const linalg::Matrix<A, R, C>& a, const linalg::Matrix<B, R, C>& b){
        std::common_type_t<A,B,double> result = 0.0;
        for(std::size_t i = 0; i < R; ++i)
            for(std::size_t j = 0; j < C; ++j)
                result += a(i,j)*b(i,j);

        return result;
    }

} // namespace lbm::linalg