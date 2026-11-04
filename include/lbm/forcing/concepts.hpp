#pragma once

#include <concepts>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>


namespace lbm::forcing {
    
    template <typename F, typename VS>
    concept ForcingScheme =
        velocity::VelocitySet<VS> &&
        requires(const F& force, Field<VS::D>& u, Real one_over_rho, Index idx, Real cu_over_cs2, const Field<VS::D>& f_idx) {
            { force.evalForceAtIndex(idx)                                }          -> std::convertible_to<Field<VS::D>>;
            { force.correctVelocity(u, one_over_rho, f_idx)              } noexcept -> std::same_as<void>;
            { force.template computeSourceTerm<0>(u, cu_over_cs2, f_idx) } noexcept -> std::same_as<Real>;
            { force.computeSourceTerm0(u, f_idx)                         } noexcept -> std::same_as<Real>;
        };

} // namespace lbm::forcing