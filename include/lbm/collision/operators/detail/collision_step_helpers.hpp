#pragma once

#include <lbm/types.hpp>
#include <lbm/equilibrium/concepts.hpp>
#include <lbm/equilibrium/evaluate_at_q.hpp>
#include <lbm/moments/macro_state.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/collision/operators/detail/relax.hpp>
#include <lbm/forcing/concepts.hpp>


namespace lbm::collision::detail {

    template <velocity::VelocitySet VS, equilibrium::EquilibriumPolicy<VS::D> EqPolicy>
    [[nodiscard]] constexpr equilibrium::EquilibriumAtQ precomputeForCollision(
        const moments::MacroState<VS::D>& ms, Real aux,
        PopIndex q, const EqPolicy& eq_policy
    ) noexcept {
        return equilibrium::evaluateAtQ<VS>(ms.rho, ms.u, aux, q, eq_policy);
    }


    template <velocity::VelocitySet VS, forcing::ForcingScheme<VS> F, equilibrium::EquilibriumPolicy<VS::D> EqPolicy>
    [[nodiscard]] constexpr Real relaxRestWithForcing(
        Real f, Real omega, Real forcing_weight, const Field<VS::D>& force,
        const moments::MacroState<VS::D>& ms, Real aux, const EqPolicy& eq_policy
    ) noexcept {
        const Real f_eq = eq_policy.compute0(aux);
        return relaxWithForcing0<VS, F>(f, f_eq, omega, forcing_weight, ms.u, force);
    }

} // namespace lbm::collision::detail