#pragma once

namespace lbm::utils {

    template<typename T>
    constexpr T frac(const int numerator, const int denominator) noexcept {
        return T(numerator) / denominator;
    }

} // namespace lbm::utils