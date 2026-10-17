#pragma once

#include <lbm/linalg/detail/type_check.hpp>

namespace lbm::linalg {

    struct SumOp {
        template <detail::Arithmetic A, detail::Arithmetic B>
        [[nodiscard]] static constexpr auto apply(A a, B b) noexcept {
            return a + b;
        }

        template <detail::Arithmetic T>
        [[nodiscard]] static constexpr T identity() noexcept { return T{0}; }
    };

} // namespace lbm::linalg