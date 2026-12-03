#pragma once

#include <span>

#include <tbx/linalg/operators/elementwise/product.hpp>

#include <lbm/types.hpp>
#include <lbm/moments/macro_state.hpp>
#include <lbm/moments/moments.hpp>
#include <lbm/moments/compute_moments.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/equilibrium/concepts.hpp>

namespace lbm::moments {
    
    template <velocity::VelocitySet VS, equilibrium::EquilibriumPolicy<VS::D> EqPolicy>
    [[nodiscard]] constexpr MacroState<VS::D> computeMacroState(
        std::span<const Real, VS::Q> f, const EqPolicy& eq_policy
    ) noexcept {
        using tbx::linalg::operator*;
        const Moments<VS::D> m      = computeMoments<VS>(f);
        const Real one_over_rho_ref = eq_policy.oneOverRhoRef(m.rho);
        return { .rho = m.rho, .one_over_rho_ref = one_over_rho_ref, .u = one_over_rho_ref * m.j };
    }

 
} // namespace lbm::moments