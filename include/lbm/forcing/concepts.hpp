#pragma once

#include <concepts>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>


namespace lbm::force {
    
    template <typename F, typename VS>
    concept ForcingScheme =
        velocity::VelocitySet<VS> &&
        requires(const F& force, const Field<VS::D>& u, Real rho, Index idx, PopIndex q, const Field<VS::D>& f_idx) {
            { force.evalForceAtIndex(idx)          }          -> std::same_as<Field<VS::D>>;
            { force.correctVelocity(u, rho, f_idx) } noexcept -> std::same_as<Field<VS::D>>;
            { force.computeSourceTerm(u, q, f_idx) } noexcept -> std::same_as<Populations<VS::Q>>;
        };

} // namespace lbm::force