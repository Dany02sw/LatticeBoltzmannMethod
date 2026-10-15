#pragma once

#include <cstddef>
#include <array>
#include <concepts>

#include <lbm/linalg/detail/type_check.hpp>
#include <lbm/linalg/operators/reduction/policies.hpp>

namespace lbm::linalg {

    namespace detail {
    
        template <typename Op, typename T>
        concept ReductionOperator = requires(T& result, T current) {
            { Op::template identity<T>()             } -> std::same_as<T>;
            { Op::template apply<T>(result, current) } -> std::same_as<void>;
        };
    
    } // namespace detail


    template<typename Op, detail::Arithmetic T, std::size_t N>
        requires detail::ReductionOperator<Op, T>
    [[nodiscard]] constexpr T reduction(const std::array<T, N>& a) noexcept {
        T result = Op::template identity<T>();
        for (std::size_t i = 0; i < N; ++i)
            Op::template apply<T>(result, a[i]);
        return result;
    }

} // namespace lbm::linalg