#pragma once

#include <type_traits>
#include <array>
#include <cstddef>

#include <lbm/linalg/matrix.hpp>
#include <lbm/linalg/detail/type_check.hpp>

namespace lbm::linalg {
    
    template<typename A, typename B, std::size_t R, std::size_t C>
        requires detail::ArithmeticPair<A, B>
    [[nodiscard]] constexpr Matrix<std::common_type_t<A,B>, R, C> outer(
        const std::array<A,R>& a,
        const std::array<B,C>& b
    ) noexcept {
        Matrix<std::common_type_t<A,B>, R, C> result{};
        for(std::size_t i = 0; i < R; ++i)
            for(std::size_t j = 0; j < C; ++j)
                result(i,j) = a[i]*b[j];

        return result;
    }
    
} // namespace lbm::linalg