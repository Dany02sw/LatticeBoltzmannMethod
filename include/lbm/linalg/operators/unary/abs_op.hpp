#pragma once

#include <cmath>

#include <lbm/linalg/detail/type_check.hpp>

namespace lbm::linalg {

    struct AbsOp {
        template <detail::Arithmetic T>
        [[nodiscard]] static constexpr T apply(T a) noexcept { return std::abs(a); }
    };

} // namespace lbm::linalg