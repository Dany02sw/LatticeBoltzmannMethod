#pragma once

#include <lbm/types.hpp>

namespace sim::features {

    enum class PoiseuilleKind { Plane, Hagen };

    template <PoiseuilleKind PK> struct PoiseuilleForcingTraits;
    template <> struct PoiseuilleForcingTraits<PoiseuilleKind::Plane> { static constexpr lbm::Real forcing_coeff = lbm::Real(8);  };
    template <> struct PoiseuilleForcingTraits<PoiseuilleKind::Hagen> { static constexpr lbm::Real forcing_coeff = lbm::Real(16); };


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

} // namespace sim::features