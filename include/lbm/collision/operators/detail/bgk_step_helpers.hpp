#pragma once

#include <lbm/types.hpp>
#include <lbm/linalg/operators/inner.hpp>
#include <lbm/equilibrium/concepts.hpp>
#include <lbm/equilibrium/evaluate_at_q.hpp>
#include <lbm/moments/macro_state.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/collision/operators/detail/relax.hpp>
#include <lbm/forcing/concepts.hpp>


namespace lbm::collision::detail {

    template <velocity::VelocitySet VS, equilibrium::EquilibriumPolicy EqPolicy>
    [[nodiscard]] constexpr equilibrium::EquilibriumAtQ precomputeForCollision(
        const moments::MacroState<VS::D>& ms, Real u2_over_2cs2,
        PopIndex q, const EqPolicy& eq_policy
    ) noexcept {
        return equilibrium::evaluateAtQ<VS>(ms.rho, ms.u, u2_over_2cs2, q, eq_policy);
    }


    template <velocity::VelocitySet VS, forcing::ForcingScheme<VS> F, equilibrium::EquilibriumPolicy EqPolicy>
    [[nodiscard]] constexpr Real bgkStep0(
        Real f, Real omega, Real forcing_weight, const Field<VS::D>& force,
        const moments::MacroState<VS::D>& ms, Real u2_over_2cs2, const EqPolicy& eq_policy
    ) noexcept {
        const Real f_eq = eq_policy.compute0(ms.rho, u2_over_2cs2);
        return relaxWithForcing0<VS, F>(f, f_eq, omega, forcing_weight, ms.u, force);
    }

} // namespace lbm::collision::detail