#pragma once

#include <cstddef>
#include <concepts>

namespace sim::utils {

    template <typename F, typename ReturnType, typename... Args>
    concept ProductoryCallable = requires(F f, std::size_t i, Args&&... args) {
        { f(i, args...) } -> std::convertible_to<ReturnType>;
    };

    template <std::size_t N, typename T, ProductoryCallable<T> F>
    [[nodiscard]] constexpr T productory(F&& f, T initial_value = T(1)) noexcept {
        if constexpr (N == 0) {
            return T{1};
        } else {
            T result = initial_value;
            for (std::size_t i = 1; i < N; ++i)
                result *= f(i);
            return result;
        }
    }
    

    template <std::size_t N, typename T>
    [[nodiscard]] constexpr T pow(const T base) noexcept {
        return productory<N, T>([base](std::size_t) { return base; }, base);
    }


    // template <std::size_t N, typename T>
    // [[nodiscard]] constexpr T pow(const T base) noexcept {
    //     if constexpr (N == 0) {
    //         return T{1};
    //     } else {
    //         T result = base;
    //         for (std::size_t i = 1; i < N; ++i)
    //             result *= base;
    //         return result;
    //     }
    // }

} // namespace sim::utils