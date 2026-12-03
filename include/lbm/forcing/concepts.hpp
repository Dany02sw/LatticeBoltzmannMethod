#pragma once

#include <concepts>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/forcing/traits.hpp>


namespace lbm::forcing {
    
    template <typename F, typename VS>
    concept ForcingScheme =
        velocity::VelocitySet<VS> &&
        requires(
            const F& force, Field<VS::D>& u, Real one_over_rho_ref, Index idx, Real cu_over_cs2, PopIndex q, const Field<VS::D>& f_idx
        ) {
            { force.evalForceAtIndex(idx)                       } noexcept -> std::convertible_to<Field<VS::D>>;
            { force.correctVelocity(u, one_over_rho_ref, f_idx)     } noexcept -> std::same_as<void>;
            { force.computeSourceTerm(u, cu_over_cs2, q, f_idx) } noexcept -> std::same_as<Real>;
            { force.computeSourceTerm0(u, f_idx)                } noexcept -> std::same_as<Real>;
        };

        
    template <typename F, typename VS>
    concept ActiveForcingScheme =
        velocity::VelocitySet<VS> &&
        ForcingScheme<F, VS>      &&
        is_active_forcing_scheme_v<F>;

} // namespace lbm::forcing