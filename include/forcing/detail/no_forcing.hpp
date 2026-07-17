#pragma once

#include <alias>
#include <velocity/velocity.hpp>

namespace lbm::force {
    
    template <velocity::VelocitySet VS>
    struct NoForcing{
        
        Field<VS::D> correctVelocity(const Field<VS::D>& u_raw, Real/*rho*/, Index /*idx*/) const {
            return u_raw;
        }

        Field<VS::Q> sourceTerm(const Field<VS::D>& /*u*/, Index /*idx*/) const {
                return {};
        }
            
    };

} // namespace lbm::force