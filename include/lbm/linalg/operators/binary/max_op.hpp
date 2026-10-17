#pragma once

#include <algorithm>
#include <limits>

#include <lbm/linalg/detail/type_check.hpp>

namespace lbm::linalg {

    struct MaxOp {
        template <detail::Arithmetic A, detail::Arithmetic B>
        [[nodiscard]] static constexpr auto apply(A a, B b) noexcept {
            return std::max(a, b);
        }

        template <detail::Arithmetic T>
        [[nodiscard]] static constexpr T identity() noexcept { return std::numeric_limits<T>::lowest(); }
    };

} // namespace lbm::linalg