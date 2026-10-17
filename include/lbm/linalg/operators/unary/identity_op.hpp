#pragma once

#include <lbm/linalg/detail/type_check.hpp>

namespace lbm::linalg {

    struct IdentityOp {
        template <detail::Arithmetic T>
        [[nodiscard]] static constexpr T apply(T a) noexcept { return a; }
    };

} // namespace lbm::linalg