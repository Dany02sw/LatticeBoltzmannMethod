#pragma once

#include <array>
#include <cstddef>
#include <algorithm>
#include <cstdlib>
#include <cmath>

#include <lbm/linalg/detail/type_check.hpp>
#include <lbm/linalg/operators/inner.hpp>

namespace lbm::linalg {

    template<std::size_t N, typename A>
        requires detail::Arithmetic<A>
    [[nodiscard]] constexpr A L2Norm(const std::array<A,N>& a){
        return std::sqrt(inner(a, a));
    }

    template<std::size_t N, typename A>
        requires detail::Arithmetic<A>
    [[nodiscard]] constexpr A L2NormSquared(const std::array<A,N>& a){
        return inner(a, a);
    }

    template<std::size_t N, typename A>
        requires detail::Arithmetic<A>
    [[nodiscard]] constexpr A LInfNorm(const std::array<A,N>& a){
        A inf_norm{std::abs(a[0])};
        for(std::size_t i{1}; i < a.size(); ++i)
            inf_norm = std::max(inf_norm, std::abs(a[i]));
        return inf_norm;
    }

    template<std::size_t N, typename A>
        requires detail::Arithmetic<A>
    [[nodiscard]] constexpr A L1Norm(const std::array<A,N>& a){
        A L1_norm{std::abs(a[0])};
        for(std::size_t i{1}; i < a.size(); ++i)
            L1_norm += std::abs(a[i]);
        return L1_norm;
    }

} // namespace lbm::linalg