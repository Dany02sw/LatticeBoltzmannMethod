#pragma once

#include <lbm/types.hpp>
#include <lbm/linalg/operators/inner.hpp>
#include <lbm/equilibrium/concepts.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/velocity/hermite_constants.hpp>


namespace lbm::equilibrium {

    template <velocity::VelocitySet VS, EquilibriumPolicy EqPolicy>
    [[nodiscard]] constexpr Populations<VS::Q> computeDistribution(
        const EqPolicy& eq_policy,
        Real rho, const Field<VS::D>& u
    ) noexcept {
        using HC = velocity::HermiteConstants<VS>;
        Populations<VS::Q> f_eq;
        const Real u2_over_2cs2 = HC::one_over_two_times_cs2 * linalg::inner(u, u);
        f_eq[0] = eq_policy.compute0(rho, u2_over_2cs2);
        for (PopIndex q = 1; q < VS::Q; ++q) {
            const Real cu = linalg::inner(VS::c[q], u);
            f_eq[q]       = eq_policy.compute(rho, u2_over_2cs2, cu, q);
        }
        return f_eq;
    }

} // namespace lbm::equilibrium