#pragma once

#include <lbm/linalg/detail/type_check.hpp>

namespace lbm::linalg::detail {

    struct ProductOp {
        template <Arithmetic A, Arithmetic B>
        [[nodiscard]] static constexpr auto apply(A a, B b) noexcept {
            return a * b;
        }

        template <Arithmetic T>
        [[nodiscard]] static constexpr T identity() noexcept { return T{1}; }
    };

} // namespace lbm::linalg::detail