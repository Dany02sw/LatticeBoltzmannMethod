#pragma once

#include <lbm/types.hpp>

namespace sim::features {

    enum class PoiseuilleKind { Standard, Hagen };

    template <PoiseuilleKind PK> struct PoiseuilleForcingTraits;
    template <> struct PoiseuilleForcingTraits<PoiseuilleKind::Standard> { static constexpr lbm::Real coeff = lbm::Real(8);  };
    template <> struct PoiseuilleForcingTraits<PoiseuilleKind::Hagen>    { static constexpr lbm::Real coeff = lbm::Real(16); };


    template <lbm::Dim D>
    consteval void assertPoiseuilleDim() noexcept {
        static_assert(D >= 2, "Poiseuille flow problem is only valid for D >= 2!");
    }

    template <PoiseuilleKind PK, lbm::Dim D>
    consteval void assertPoiseuilleDim() noexcept {
        if constexpr (PK == PoiseuilleKind::Hagen)
            static_assert(D == 3, "Hagen-Poiseuille flow problem is only defined for D = 3");
        else
            assertPoiseuilleDim<D>();
    }

} // namespace sim::features