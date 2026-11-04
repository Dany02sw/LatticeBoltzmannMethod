#pragma once

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/velocity/hermite_constants.hpp>
#include <lbm/velocity/linalg/c_dot.hpp>
#include <lbm/equilibrium/concepts.hpp>

namespace lbm::equilibrium {

    struct EquilibriumAtQ {
        Real cu_over_cs2;
        Real f_eq;
    };


    template <velocity::VelocitySet VS, PopIndex Qq, EquilibriumPolicy EqPolicy>
    [[nodiscard]] constexpr EquilibriumAtQ evaluateAtQ(
        const Real rho, const Field<VS::D>& u, Real u2_over_2cs2, const EqPolicy& eq_policy
    ) noexcept {
        using HC = velocity::HermiteConstants<VS>;
        const Real cu_over_cs2 = velocity::cDot<VS, Qq>(u) * HC::one_over_cs2;                    
        const Real f_eq        = eq_policy.template compute<Qq>(rho, u2_over_2cs2, cu_over_cs2);
        return {
            .cu_over_cs2 = cu_over_cs2,
            .f_eq        = f_eq
        };
    }

} // namespace lbm::equilibrium