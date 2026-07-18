#pragma once

#include <linalg/detail/type_check.hpp>
#include <type_traits>
#include <array>
#include <cstddef>

#include <linalg/matrix.hpp>

namespace lbm::linalg {
    
    template<std::size_t R, std::size_t C, typename A, typename B>
    requires detail::ArithmeticPair<A, B>
    constexpr Matrix<std::common_type_t<A,B>, R, C> outer(const std::array<A,R>& a, const std::array<B,C>& b){
        Matrix<std::common_type_t<A,B>, R, C> result{};
        for(std::size_t i = 0; i < R; ++i)
            for(std::size_t j = 0; j < C; ++j)
                result(i,j) = a[i]*b[j];

        return result;
    }
    
} // namespace lbm::linalg