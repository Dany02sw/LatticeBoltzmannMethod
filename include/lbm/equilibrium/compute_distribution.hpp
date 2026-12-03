#pragma once

#include <lbm/types.hpp>
#include <lbm/equilibrium/concepts.hpp>
#include <lbm/equilibrium/evaluate_at_q.hpp>
#include <lbm/equilibrium/evaluate_aux.hpp>
#include <lbm/velocity/concepts.hpp>


namespace lbm::equilibrium {

    template <velocity::VelocitySet VS, EquilibriumPolicy<VS::D> EqPolicy>
    [[nodiscard]] constexpr Populations<VS::Q> computeDistribution(
        const EqPolicy& eq_policy,
        Real rho, const Field<VS::D>& u
    ) noexcept {
        Populations<VS::Q> f_eq;
        const Real aux = evaluateAux<VS>(eq_policy, rho, u);
        f_eq[0] = eq_policy.compute0(aux);
        for (PopIndex q = 1; q < VS::Q; ++q)
            f_eq[q] = evaluateAtQ<VS>(rho, u, aux, q, eq_policy).f_eq;

        return f_eq;
    }

} // namespace lbm::equilibrium