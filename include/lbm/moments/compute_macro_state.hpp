#pragma once

#include <span>

#include <tbx/linalg/operators/elementwise/product.hpp>

#include <lbm/types.hpp>
#include <lbm/moments/macro_state.hpp>
#include <lbm/moments/moments.hpp>
#include <lbm/moments/compute_moments.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/equilibrium/concepts.hpp>
#include <lbm/forcing/concepts.hpp>
#include <lbm/forcing/traits.hpp>


namespace lbm::moments {

    template <velocity::VelocitySet VS, forcing::ForcingScheme<VS> Force, equilibrium::EquilibriumPolicy EqPolicy>
    [[nodiscard]] constexpr MacroState<VS::D> computeMacroState(
        std::span<const Real, VS::Q> f, const EqPolicy& eq_policy, [[maybe_unused]] const Field<VS::D>& force
    ) noexcept {
        using tbx::linalg::operator*;
        Moments<VS::D> m = computeMoments<VS>(f);
        if constexpr (forcing::is_active_forcing_scheme_v<Force>)
            Force::correctFirstMoment(m.j, force);
        const Real one_over_rho_ref = eq_policy.oneOverRhoRef(m.rho);
        return { .rho = m.rho, .u = one_over_rho_ref * m.j };
    }
 
} // namespace lbm::moments