#pragma once

#include <array>

#include <velocity/velocity.hpp>

namespace lbm::force {
    
    template <velocity::VelocitySet VS>
    struct NoForcing{
        
        std::array<double, VS::D> correctVelocity(
            const std::array<double VS::D>& u_raw, double/*rho*/, int /*idx*/) const {
            return u_raw;
        }

        std::array<double, VS::Q> sourceTerm(
            const std::array<double VS::D>& /*u*/, int /*idx*/) const {
                return {};
        }
            
    };

} // namespace lbm::force