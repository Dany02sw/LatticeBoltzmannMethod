#pragma once

#include <velocity_sets/velocity_validation.hpp>
#include <collision/detail/collision.hpp>

namespace lbm::collision {

    using namespace lbm;

    template <velocity::VelocitySet VS, typename EQ, typename OP>
    auto makeCollisionModel(EQ eq, OP op){
        return CollisionModel<VS, EQ, OP>{std::move(eq), std::move(op)};
    }
    
} /* lbm::collision */