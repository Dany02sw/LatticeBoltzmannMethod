#pragma once

#include <cmath>

#include <lbm/types.hpp>
#include <lbm/linalg/operators/elementwise/subtraction.hpp>
#include <lbm/linalg/operators/norm/norm_l2_squared.hpp>


namespace lbm::grid::detail {

    struct L2Base {
        template <Dim D>
        [[nodiscard]] static constexpr Real nodalContribution(const Field<D>& a) noexcept {
            return linalg::normL2Squared(a);
        }

        template <Dim D>
        [[nodiscard]] static constexpr Real nodalContribution(const Field<D>& a, const Field<D>& b) noexcept {
            using linalg::operator-;
            return linalg::normL2Squared(a - b);
        }

        [[nodiscard]] static Real finalize(Real x) noexcept { return std::sqrt(x); }
    };


} // namespace lbm::grid::detail