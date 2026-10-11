#pragma once

#include <concepts>

#include <alias.hpp>
#include <velocity/validation.hpp>

namespace lbm::equilibrium {

    template <typename EQ, typename VS>
    concept EquilibriumModel = 
        velocity::VelocitySet<VS> &&
        requires(EQ eq, Real rho, const Field<VS::D>& u, Populations<VS::Q>& f_eq){
            { eq.compute(rho, u, f_eq) } -> std::same_as<void>;
        };

} // namespace lbm::equilibrium