#pragma once

#include <array>

#include <velocity/validation.hpp>
#include <equilibrium/detail/utils.hpp>
#include <linalg/inner.hpp>

namespace lbm::equilibrium {
    
    template <velocity::VelocitySet VS>
    struct IncompressibleEquilibrium{
        
        private:
            double rho_0;

        public:
            explicit IncompressibleEquilibrium(double rho_0_) :
                rho_0{rho_0_} {}

            void operator()(double rho, const std::array<double, VS::D>& u, std::array<double, VS::Q>& f_eq) const{

                const double u2 = linalg::inner(u, u);
                    
                for(int q = 0; q < VS::Q; ++q){
                    const auto   c  = velocityVector<VS>(q);
                    const double cu = linalg::inner(c, u);

                    f_eq[q] = VS::weights[q]*(rho + 
                        rho_0*((cu/VS::CS2) + (cu*cu/(2.0*VS::CS2*VS::CS2)) - u2/(2.0*VS::CS2))
                    );
                }
            }

    };

} // namespace lbm::equilibrium