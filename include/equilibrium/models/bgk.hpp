#pragma once

#include "../../velocity_sets/velocity_validation.hpp"
#include "../detail/utils.hpp"

namespace lbm::equilibrium {
    
    template <velocity::VelocitySet VS>
    struct BGKEquilibrium{

        void operator()(double rho, const std::array<double, VS::D>& u, std::array<double, VS::Q>& f_eq) const{

            const double u2 = dot(u, u);
                
            for(int q = 0; q < VS::Q; ++q){
                const auto   c  = velocityVector<VS>(q);
                const double cu = dot(c, u);

                f_eq[q] = VS::weights[q]*rho*(
                    1.0 + (cu/VS::CS2) + (cu*cu/(2.0*VS::CS2*VS::CS2)) - u2/(2.0*VS::CS2)
                );
            }
        }

    };

} /* lbm::equilibrium */