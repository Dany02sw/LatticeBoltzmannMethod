#pragma once

#include <alias.hpp>
#include <velocity/validation.hpp>
#include <velocity/utils.hpp>
#include <linalg/operators/inner.hpp>

namespace lbm::equilibrium {
    
    template <velocity::VelocitySet VS>
    struct BGKEquilibrium{

        void compute(Real rho, const Field<VS::D>& u, Populations<VS::Q>& f_eq) const noexcept {

            const Real u2 = linalg::inner(u, u);
                
            for(PopIndex q = 0; q < VS::Q; ++q){
                const Direction<VS::D> c  = velocity::velocityVector<VS>(q);
                const Real             cu = linalg::inner(c, u);

                f_eq[q] = VS::weights[q]*rho*(
                    Real(1) + (cu/VS::CS2) + (cu*cu/(Real(2)*VS::CS2*VS::CS2)) - u2/(Real(2)*VS::CS2)
                );
            }
        }

    };

} // namespace lbm::equilibrium