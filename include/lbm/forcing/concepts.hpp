#pragma once

#include <concepts>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>

namespace lbm::force {
    
    template <typename F, typename VS>
    concept ForcingScheme =
        velocity::VelocitySet<VS> &&
        requires(const F& force, const Field<VS::D>& u, Real rho, Index idx){
            { force.correctVelocity(u, rho, idx) } -> std::same_as<Field<VS::D>>;
            { force.computeSourceTerm(u, idx)    } -> std::same_as<Populations<VS::Q>>;
        };

} // namespace lbm::force