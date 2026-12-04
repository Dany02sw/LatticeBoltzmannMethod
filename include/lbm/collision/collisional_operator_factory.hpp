#pragma once

#include <lbm/types.hpp>
#include <lbm/equilibrium/concepts.hpp>
#include <lbm/collision/concepts.hpp>


namespace lbm::collision {

    template <equilibrium::EquilibriumPolicy EqPolicy, ConstructibleFromViscosity Coll>
    [[nodiscard]] constexpr auto makeCollisionalOperator(lbm::Real rho_0, lbm::Real nu) noexcept {
        return std::pair{EqPolicy::fromReferenceDensity(rho_0), Coll::fromViscosity(nu)};
    }

} // namespace lbm::collision