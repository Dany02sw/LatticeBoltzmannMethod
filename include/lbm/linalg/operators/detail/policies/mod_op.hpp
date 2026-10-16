#pragma once

#include <concepts>

namespace lbm::linalg::detail {

    struct ModOp {
        template <std::integral A, std::integral B> 
        [[nodiscard]] static constexpr auto apply(A a, B b) noexcept {
            return a % b;
        }
    };

} // namespace lbm::linalg::detail