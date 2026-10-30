#pragma once

#include <concepts>
#include <exception>

namespace lbm::velocity::detail {

    template <typename E>
    concept ExceptionWithMessage =
        std::derived_from<E, std::exception>    &&
        std::constructible_from<E, const char*>;


    template <ExceptionWithMessage E>
    consteval void require(bool condition, const char* message) {
        if (!condition)
            throw E(message);
    }

} // namespace lbm::velocity::detail