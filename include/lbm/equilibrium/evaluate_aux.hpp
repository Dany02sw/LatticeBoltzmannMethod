#pragma once

#include <tbx/linalg/operators/inner.hpp>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/velocity/hermite_constants.hpp>
#include <lbm/equilibrium/concepts.hpp>

namespace lbm::equilibrium {

    template <velocity::VelocitySet VS, EquilibriumPolicy<VS::D> EqPolicy>
    [[nodiscard]] constexpr Real evaluateAux(const EqPolicy& eq_policy, Real rho, const Field<VS::D>& u) noexcept {
        using HC = velocity::HermiteConstants<VS>;
        const Real u2_over_2cs2 = tbx::linalg::inner(u, u) * HC::one_over_2cs2;
        return eq_policy.precomputeAux(rho, u2_over_2cs2);
    }

} // namespace lbm::equilibrium