#pragma once

#include <lbm/types.hpp>
#include <lbm/linalg/operators/inner.hpp>
#include <lbm/equilibrium/concepts.hpp>
#include <lbm/moments/macro_state.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/collision/operators/detail/relax.hpp>
#include <lbm/forcing/concepts.hpp>


namespace lbm::collision::detail {

    struct Precompute {
        Real cu;
        Real f_eq;
    };


    template <velocity::VelocitySet VS, equilibrium::EquilibriumPolicy EqPolicy>
    [[nodiscard]] constexpr Precompute precomputeForCollision(
        const moments::MacroState<VS::D>& ms, Real u2_over_2cs2,
        PopIndex q, const EqPolicy& eq_policy
    ) noexcept {
        const Real cu   = linalg::inner(VS::directions[q], ms.u);                    
        const Real f_eq = eq_policy.compute(ms.rho, u2_over_2cs2, cu, q);
        return {
            .cu   = cu,
            .f_eq = f_eq
        };
    }


    template <velocity::VelocitySet VS, force::ForcingScheme<VS> F, equilibrium::EquilibriumPolicy EqPolicy>
    [[nodiscard]] constexpr Real bgkStep0(
        Real f, Real omega, Real forcing_weight, const Field<VS::D>& force,
        const moments::MacroState<VS::D>& ms, Real u2_over_2cs2, const EqPolicy& eq_policy
    ) noexcept {
        const Real f_eq = eq_policy.compute0(ms.rho, u2_over_2cs2);
        return relaxWithForcing0<VS, F>(f, f_eq, omega, forcing_weight, ms.u, force);
    }

} // namespace lbm::collision::detail