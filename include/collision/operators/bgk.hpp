#pragma once

#include <grids/grids.hpp>
#include <velocity_sets/velocity_validation.hpp>
namespace lbm::collision {

    using namespace lbm;

    template <velocity::VelocitySet VS>
    class BGKOperator{
        private: 
            const double omega;

        public: 
            explicit BGKOperator(double omega_) : omega{omega_} {}

            template <grid::Grid G>
            void apply(G& g, int idx, std::array<double, VS::Q>& f_eq) const{
                for(int q = 0; q < VS::Q; ++q)
                    g.f_new(idx, q) = g.f(idx, q) + omega*(f_eq[q] - g.f(idx, q));
            }

    };
    
} /* lbm::collision */