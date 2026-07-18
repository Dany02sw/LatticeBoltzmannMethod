#pragma once

#include <alias.hpp>
#include <grids/grids.hpp>
#include <velocity/validation.hpp>
#include <collision/detail/utils.hpp>

namespace lbm::collision {

    template <velocity::VelocitySet VS, typename EQ, typename OP>
    class CollisionModel{
        private:
            EQ eq;
            OP op;

        public:
            explicit CollisionModel(EQ eq_, OP op_) :
                eq{std::move(eq_)}, op{std::move(op_)} {}

            template<grid::Grid G>
            void collide(G& g, Index idx){
                auto [rho, u] = computeMoments<VS>(g, idx);
                Field<VS::Q> f_eq;
                eq(rho, u, f_eq);
                op.apply(g, idx, f_eq);
            }
    };

} // namespace lbm::collision