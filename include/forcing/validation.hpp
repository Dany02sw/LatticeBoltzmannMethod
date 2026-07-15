#pragma once

#include <concepts>
#include <array>

#include <velocity/validation.hpp>

namespace lbm::force {
    
    template <typename F, typename VS>
    concept Force =
        velocity::VelocitySet<VS> &&
        requires(const F& force, const std::array<double, VS::D>& u, double rho, int idx){
            { force.correctVelocity(u, rho, idx) } -> std::same_as<std::array<double, VS::D>>;
            { force.computeSource(u, idx) }        -> std::same_as<std::array<double, VS::Q>>;
        };

} // namespace lbm::force