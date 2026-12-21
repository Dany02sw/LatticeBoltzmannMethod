#pragma once

#include <tbx/linalg/operators/elementwise/product.hpp>
#include <tbx/linalg/operators/elementwise/sum_in_place.hpp>

#include <lbm/types.hpp>

namespace lbm::forcing::detail {

    template <Dim D>
    constexpr void firstMomentCorrection(Field<D>& j, Real coeff, const Field<D>& f) noexcept {
        using tbx::linalg::operator*;
        using tbx::linalg::operator+=;
        j += coeff * f;
    }

} // namespace lbm::forcing::detail