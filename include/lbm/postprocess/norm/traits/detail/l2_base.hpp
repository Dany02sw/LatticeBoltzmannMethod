#pragma once

#include <tbx/linalg/operators/elementwise/subtraction.hpp>
#include <tbx/linalg/operators/norm/norm_l2_squared.hpp>

#include <lbm/types.hpp>


namespace lbm::postprocess::detail {

    struct L2Base {
        template <typename V>
        [[nodiscard]] static constexpr Real nodalContribution(const V& a) noexcept {
            return tbx::linalg::normL2Squared(a);
        }

        template <typename V>
        [[nodiscard]] static constexpr Real nodalContribution(const V& a, const V& b) noexcept {
            using tbx::linalg::operator-;
            return tbx::linalg::normL2Squared(a - b);
        }
 
    };

} // namespace lbm::postprocess::detail