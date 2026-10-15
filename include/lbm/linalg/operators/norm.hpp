#pragma once

#include <array>
#include <cstddef>
#include <algorithm>
#include <cstdlib>
#include <cmath>

#include <lbm/linalg/detail/type_check.hpp>
#include <lbm/linalg/operators/inner.hpp>

namespace lbm::linalg {

    template<detail::Arithmetic A, std::size_t N>
    [[nodiscard]] constexpr A L2Norm(const std::array<A,N>& a) noexcept {
        return std::sqrt(inner(a, a));
    }

    template<detail::Arithmetic A, std::size_t N>
    [[nodiscard]] constexpr A L2NormSquared(const std::array<A,N>& a) noexcept {
        return inner(a, a);
    }

    template<detail::Arithmetic A, std::size_t N>
    [[nodiscard]] constexpr A LInfNorm(const std::array<A,N>& a) noexcept {
        A inf_norm = A(std::abs(a[0]));
        for(std::size_t i = 1; i < a.size(); ++i)
            inf_norm = std::max(inf_norm, std::abs(a[i]));
        return inf_norm;
    }

    template<detail::Arithmetic A, std::size_t N>
    [[nodiscard]] constexpr A L1Norm(const std::array<A,N>& a) noexcept {
        A L1_norm = A(std::abs(a[0]));
        for(std::size_t i = 1; i < a.size(); ++i)
            L1_norm += std::abs(a[i]);
        return L1_norm;
    }

} // namespace lbm::linalg