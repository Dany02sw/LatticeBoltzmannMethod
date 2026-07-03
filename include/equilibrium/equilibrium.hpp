#pragma once

#include <concepts>

#include "../velocity_sets/velocity_validation.hpp"
#include "models/bgk.hpp"

namespace lbm::equilibrium {

    using namespace lbm;

    template <typename EQ, typename VS>
    concept EquilibriumModel = 
        velocity::VelocitySet<VS> &&
        requires(EQ eq, double rho, std::array<double, VS::D> u, std::array<double, VS::Q>& f_eq){
            { eq(rho, u, f_eq) } -> std::same_as<void>;
        };

    
} /* lbm::equilibrium */