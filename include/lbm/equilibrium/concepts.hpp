#pragma once

#include <concepts>

#include <lbm/types.hpp>


namespace lbm::equilibrium {

    template <typename P>
    concept EquilibriumPolicy = requires(const P& p, Real rho, Real u2_over_2cs2, Real cu_over_cs2) {
        { p.template compute<0>(rho, u2_over_2cs2, cu_over_cs2) } noexcept -> std::same_as<Real>;
        { p.compute0(rho, u2_over_2cs2)                         } noexcept -> std::same_as<Real>;
    };

} // namespace lbm::equilibrium