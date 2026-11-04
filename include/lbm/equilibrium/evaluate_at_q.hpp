#pragma once

#include <lbm/types.hpp>
#include <lbm/linalg/operators/inner.hpp>
#include <lbm/equilibrium/concepts.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/velocity/hermite_constants.hpp>


namespace lbm::equilibrium {

    struct EquilibriumAtQ {
        Real cu_over_cs2;
        Real f_eq;
    };


    template <velocity::VelocitySet VS, EquilibriumPolicy EqPolicy>
    [[nodiscard]] constexpr EquilibriumAtQ evaluateAtQ(
        Real rho, const Field<VS::D>& u, Real u2_over_2cs2,
        PopIndex q, const EqPolicy& eq_policy
    ) noexcept {
        using HC = velocity::HermiteConstants<VS>;
        const Real cu_over_cs2 = linalg::inner(VS::c[q], u) * HC::one_over_cs2;                    
        const Real f_eq        = eq_policy.compute(rho, u2_over_2cs2, cu_over_cs2, q);
        return {
            .cu_over_cs2 = cu_over_cs2,
            .f_eq        = f_eq
        };
    }

} // namespace lbm::equilibrium