#pragma once

#include <array>

#include <velocity/validation.hpp>
#include <velocity/utils.hpp>
#include <linalg/operators/inner.hpp>

namespace lbm::equilibrium {
    
    template <velocity::VelocitySet VS>
    struct BGKEquilibrium{

        void operator()(double rho, const std::array<double, VS::D>& u, std::array<double, VS::Q>& f_eq) const{

            const double u2 = linalg::inner(u, u);
                
            for(int q = 0; q < VS::Q; ++q){
                const auto   c  = velocityVector<VS>(q);
                const double cu = linalg::inner(c, u);

                f_eq[q] = VS::weights[q]*rho*(
                    1.0 + (cu/VS::CS2) + (cu*cu/(2.0*VS::CS2*VS::CS2)) - u2/(2.0*VS::CS2)
                );
            }
        }

    };

} // namespace lbm::equilibrium