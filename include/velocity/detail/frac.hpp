#pragma once

namespace lbm::velocity::detail {

    template<typename T>
    constexpr T frac(const int numerator, const int denominator) noexcept {
        return T(numerator) / denominator;
    }

} // namespace lbm::velocity::detail