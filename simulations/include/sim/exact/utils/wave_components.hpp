#pragma once

#include <cstddef>
#include <cmath>
#include <lbm/types.hpp>

namespace sim::exact {

    template <std::size_t Component, lbm::Dim D>
    [[nodiscard]] constexpr lbm::Real kComponent(lbm::Real k, const lbm::Coords<D>& coords) noexcept {
        return k * coords[Component];
    }

    template <std::size_t C, lbm::Dim D>
    [[nodiscard]] lbm::Real cosKComponent(lbm::Real k, const lbm::Coords<D>& c) noexcept {
        return std::cos(kComponent<C>(k, c));
    }

    template <std::size_t C, lbm::Dim D>
    [[nodiscard]] lbm::Real sinKComponent(lbm::Real k, const lbm::Coords<D>& c) noexcept {
        return std::sin(kComponent<C>(k, c));
    }

    template <std::size_t C1, std::size_t C2, lbm::Dim D>
    [[nodiscard]] lbm::Real cosKSum(lbm::Real k, const lbm::Coords<D>& c) noexcept {
        return cosKComponent<C1>(k, c) + cosKComponent<C2>(k, c);
    }

    template <std::size_t C1, std::size_t C2, lbm::Dim D>
    [[nodiscard]] lbm::Real sinKC1cosKC2(lbm::Real k, const lbm::Coords<D>& c) noexcept {
        return sinKComponent<C1>(k, c) * cosKComponent<C2>(k, c);
    }

    inline lbm::Real expMinusRateT(lbm::Real k, lbm::Iteration t) noexcept {
        return std::exp(- k * t);
    }

    inline lbm::Real scaledExpMinusRateT(lbm::Real a, lbm::Real k, lbm::Iteration t) noexcept {
        return a * std::exp(- k * t);
    }

} // namespace sim::exact