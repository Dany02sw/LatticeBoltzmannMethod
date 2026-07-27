#pragma once

#include <vector>
#include <cstddef>

#include <linalg/detail/type_check.hpp>
#include <linalg/detail/type_traits.hpp>

namespace lbm::linalg {

    // --- in-place multiplication vector by scalar ---
    template <std::size_t N, typename A, typename B>
    requires detail::ArithmeticPair<A, B>
    constexpr std::vector<A>& operator*=(std::vector<A>& a, const B& b){
        for(std::size_t i = 0; i < N; ++i)
            a[i] = static_cast<A>(a[i] * b);
        return a;
    }
    

    // --- in-place multiplication scalar by vector ---
    template <std::size_t N, typename A, typename B>
    requires detail::ArithmeticPair<A, B>
    constexpr std::vector<A>& operator*=(const A& a, std::vector<B>& b){
        return b *= a;
    }

} // namespace lbm::linalg