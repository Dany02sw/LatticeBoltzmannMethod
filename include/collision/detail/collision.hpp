#pragma once

#include <concepts>

#include <grids/grids.hpp>
#include <velocity_sets/velocity_validation.hpp>
#include <utils.hpp>

namespace lbm::collision {

    using namespace lbm;

    template<typename CM, typename G>
    concept CollisionModelConcept = requires(CM cm, G& g, int idx) {
        cm.collide(g, idx);
    };

    template <velocity::VelocitySet VS, typename EQ, typename OP>
    class CollisionModel{
        private:
            EQ eq;
            OP op;

        public:
            explicit CollisionModel(EQ eq_, OP op_) :
                eq{std::move(eq_)}, op{std::move(op_)} {}

            template<lbm::Grid G>
            void collide(G& g, int idx){
                auto [rho, u] = computeMoments(g, idx);
                std::array<double, VS::Q> f_eq;
                eq(rho, u, f_eq);
                op.apply(g, idx, f_eq);
            }
    };

} /* lbm::collision */