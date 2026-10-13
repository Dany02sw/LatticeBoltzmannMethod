#pragma once

#include <lbm/types.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/velocity/concepts.hpp>

namespace lbm::collision {

    template <velocity::VelocitySet VS>
    class BGKOperator{

        public: 
            explicit BGKOperator(Real omega_) noexcept : omega{omega_} {}

            template <grid::Grid G>
            void apply(G& g, Index idx, const Populations<VS::Q>& f_eq) const noexcept {
                for(PopIndex q = 0; q < VS::Q; ++q)
                    g.f_new(idx, q) = g.f(idx, q) + omega*(f_eq[q] - g.f(idx, q));
            }

        private: 
            const Real omega;

    };
    
} // namespace lbm::collision