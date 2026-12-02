#pragma once

#include <concepts>
#include <utility>
#include <lbm/types.hpp>
#include <sim/exact/detail/wrap_exact.hpp>

namespace sim::exact {

    template <typename Self, lbm::Dim D>
    concept MacroStateExact = requires(const Self& self, const lbm::Coords<D>& c, lbm::Iteration t) {
        { self.rho(c, self.precompute(t)) } noexcept -> std::convertible_to<lbm::Real>;
        { self.u(c, self.precompute(t))   } noexcept -> std::convertible_to<lbm::Field<D>>;
    };

    enum class ExactField { Density, Velocity };

    template <lbm::Dim D, ExactField EF, MacroStateExact<D> Self>
    [[nodiscard]] auto wrapExactField(Self self, lbm::Iteration t) noexcept {
        return detail::wrapExact<D>(
            std::move(self), t,
            [] (const Self& self, const lbm::Coords<D>& c, const auto& p) noexcept {
                if constexpr (EF == ExactField::Density) return self.rho(c, p);
                else                                     return self.u(c, p);
            }
        );
    }

} // namespace sim::exact