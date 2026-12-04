#pragma once

#include <concepts>

#include <lbm/types.hpp>


namespace lbm::equilibrium {

    template <typename P>
    concept EquilibriumPolicy = requires(
        const P& p, Real rho, Real u2_over_2cs2, Real cu_over_cs2, PopIndex q, Real aux
    ) {
        { p.compute(rho, aux, cu_over_cs2, q) } noexcept -> std::same_as<Real>;
        { p.compute0(aux)                     } noexcept -> std::same_as<Real>;
        { p.precomputeAux(rho, u2_over_2cs2)  } noexcept -> std::same_as<Real>;
        { p.oneOverRhoRef(rho)                } noexcept -> std::same_as<Real>;
    };


    template <typename P>
    concept ConstructibleFromReferenceDensity = requires (Real rho_0) {
        { P::fromReferenceDensity(rho_0) } noexcept -> std::same_as<P>;
    };

} // namespace lbm::equilibrium