#pragma once

#include <concepts>
#include <utility>
#include <lbm/types.hpp>

namespace sim::exact::detail {

    template <lbm::Dim D, typename Self, typename Fn>
    [[nodiscard]] auto wrapExact(Self self, lbm::Iteration t, Fn&& fn) noexcept {
        auto p = self.precompute(t);
        return [self = std::move(self), p, fn = std::forward<Fn>(fn)] (const lbm::Coords<D>& coords) {
            return fn(self, coords, p);
        };
    }


    template <typename Self, lbm::Dim D>
    concept MacroStateExact = requires(const Self& self, const lbm::Coords<D>& c, lbm::Iteration t) {
        { self.rho(c, self.precompute(t)) } noexcept -> std::convertible_to<lbm::Real>;
        { self.u(c, self.precompute(t))   } noexcept -> std::convertible_to<lbm::Field<D>>;
    };

    enum class ExactField { Density, Velocity };

    template <lbm::Dim D, ExactField EF, MacroStateExact<D> Self>
    [[nodiscard]] auto wrapExactField(Self self, lbm::Iteration t) noexcept {
        return wrapExact<D>(
            std::move(self), t,
            [] (const Self& self, const lbm::Coords<D>& c, const auto& p) noexcept {
                if constexpr (EF == ExactField::Density) return self.rho(c, p);
                else                                     return self.u(c, p);
            }
        );
    }

} // namespace sim::exact::detail