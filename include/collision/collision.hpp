#pragma once

#include <concepts>

#include "../grids/grids.hpp"
#include "../velocity_sets/velocity_validation.hpp"
#include "detail/utils.hpp"

namespace lbm::collision {

    using namespace lbm;

    template<typename CM, typename G>
    concept CollisionModel = requires(CM cm, G& g, int idx) {
        cm.collide(g, idx);
    };

    template <typename EQ, typename OP, velocity::VelocitySet VS>
    class CollisionModel{
        private:
            EQ eq;
            OP op;

        public:
            template<lbm::Grid G>
            void collide(G& g, int idx){
                auto [rho, u] = computeMoments(g, idx);
                std::array<double, VS::Q> f_eq;
                eq(rho, u, f_eq);
                op.apply(g, idx, f_eq);
            }
    };

} /* lbm::collision */