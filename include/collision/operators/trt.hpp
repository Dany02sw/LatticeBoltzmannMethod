#pragma once

#include <grids/grids.hpp>
#include <velocity/validation.hpp>
namespace lbm::collision {

    template <velocity::VelocitySet VS>
    class TRTOperator{
        private: 
            const double omega_plus, omega_minus;

        public: 
            explicit TRTOperator(double omega_plus_) :
                omega_plus{omega_plus_},
                omega_minus{(16.0 - 8.0*omega_plus_)/(8.0 - omega_plus_)} {}

            explicit TRTOperator(double omega_plus_, double omega_minus_) :
                omega_plus{omega_plus_},
                omega_minus{omega_minus_} {}

            template <grid::Grid G>
            void apply(G& g, int idx, std::array<double, VS::Q>& f_eq) const{
                for(int q = 0; q < VS::Q; ++q){

                    const int q_opp = VS::opp[q];

                    const double f_sym  = 0.5*(g.f(idx, q) + g.f(idx, q_opp));
                    const double f_asym = 0.5*(g.f(idx, q) - g.f(idx, q_opp));

                    const double f_eq_sym  = 0.5*(f_eq(q) + f_eq(q_opp));
                    const double f_eq_asym = 0.5*(f_eq(q) - f_eq(q_opp));
                    
                    g.f_new(idx, q) = g.f(idx, q) 
                                      - omega_plus*(f_sym - f_eq_sym)
                                      - omega_minus*(f_asym - f_eq_asym);
                }
            }

    };
    
} // namespace lbm::collision