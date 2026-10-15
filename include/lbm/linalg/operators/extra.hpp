#pragma once

#include <vector>
#include <cstddef>

#include <lbm/linalg/detail/type_check.hpp>
#include <lbm/linalg/detail/type_traits.hpp>

namespace lbm::linalg {

    template <typename A, typename B>
        requires detail::ArithmeticPair<A, B>
    [[nodiscard]] constexpr std::vector<A>& operator*=(std::vector<A>& a, const B& b) noexcept {
        for(std::size_t i = 0; i < a.size(); ++i)
            a[i] = static_cast<A>(a[i] * b);
        return a;
    }
    

    template <typename A, typename B>
        requires detail::ArithmeticPair<A, B>
    [[nodiscard]] constexpr std::vector<A>& operator*=(const A& a, std::vector<B>& b) noexcept {
        return b *= a;
    }

} // namespace lbm::linalg