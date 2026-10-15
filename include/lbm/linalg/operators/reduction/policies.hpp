#pragma once

#include <lbm/linalg/detail/type_check.hpp>

namespace lbm::linalg {

    struct SumOp {
        template <detail::Arithmetic T>
        [[nodiscard]] static constexpr T identity() noexcept { return T{0}; }

        template <detail::Arithmetic T>
        static constexpr void apply(T& result, T current) noexcept { result += current; }
    };

    
    struct ProdOp {
        template <detail::Arithmetic T>
        [[nodiscard]] static constexpr T identity() noexcept { return T{1}; }

        template <detail::Arithmetic T>
        static constexpr void apply(T& result, T current) noexcept { result *= current; }
    };

} // namespace lbm::linalg