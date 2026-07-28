#pragma once

namespace cpptls {

    template<typename T>
    constexpr T frac(const int numerator, const int denominator) noexcept {
        return T(numerator) / denominator;
    }

} // namespace cpptls