#pragma once

#include <lbm/linalg/detail/type_check.hpp>

namespace lbm::linalg::detail {

    struct SubtractionOp {
        template <Arithmetic A, Arithmetic B>
        [[nodiscard]] static constexpr auto apply(A a, B b) noexcept {
            return a - b;
        }
    };

} // namespace lbm::linalg::detail