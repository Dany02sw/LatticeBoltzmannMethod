#pragma once

#include <lbm/types.hpp>

namespace sim::features {

    enum class PoiseuilleKind { Plane, Hagen };

    template <PoiseuilleKind PK> struct PoiseuilleTraits;
    template <> struct PoiseuilleTraits<PoiseuilleKind::Plane> { static constexpr lbm::Real forcing_coeff = lbm::Real(8);  };
    template <> struct PoiseuilleTraits<PoiseuilleKind::Hagen> { static constexpr lbm::Real forcing_coeff = lbm::Real(16); };


    template <lbm::Dim D>
    consteval void assertPlanePoiseuilleDim() noexcept {
        static_assert(D >= 2, "Poiseuille flow problem is only valid for D >= 2!");
    }

    
    template <lbm::Dim D>
    consteval void assertHagenPoiseuilleDim() noexcept {
        static_assert(D == 3, "Hagen-Poiseuille flow problem is only defined for D = 3");
    }


    template <PoiseuilleKind PK, lbm::Dim D>
    consteval void assertPoiseuilleDim() noexcept {
        if constexpr (PK == PoiseuilleKind::Hagen)
            assertHagenPoiseuilleDim<D>();
        else
            assertPlanePoiseuilleDim<D>();
    }


    template <PoiseuilleKind PK>
    [[nodiscard]] constexpr lbm::Real poiseuilleBodyForce(
        lbm::Real nu, lbm::Real rho_0, lbm::Real channel_amplitude, lbm::Real max_u
    ) noexcept {
        return features::PoiseuilleTraits<PK>::forcing_coeff * rho_0 * nu * max_u / (channel_amplitude * channel_amplitude);
    }

    template <PoiseuilleKind PK>
    [[nodiscard]] constexpr lbm::Real poiseuilleExactPrefactor(
        lbm::Real nu, lbm::Real rho_0, lbm::Real channel_amplitude, lbm::Real max_u
    ) noexcept {
        constexpr lbm::Real exact_divisor = PoiseuilleTraits<PK>::forcing_coeff / lbm::Real(4); 
        return poiseuilleBodyForce<PK>(nu, rho_0, channel_amplitude, max_u) / (exact_divisor * rho_0 * nu);
    }

} // namespace sim::features