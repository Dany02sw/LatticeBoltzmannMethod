#pragma once

#include <lbm/linalg/detail/type_check.hpp>
#include <lbm/linalg/detail/type_traits.hpp>

namespace lbm::linalg::detail {

    struct DivisionOp {
        template <Arithmetic A, Arithmetic B>
        [[nodiscard]] static constexpr auto apply(A a, B b) noexcept {
            using R = division_comm_t<A, B>;
            return static_cast<R>(a) / static_cast<R>(b);
        }
    };

} // namespace lbm::linalg::detail