#pragma once

#include <velocity/validation.hpp>
#include <collision/detail/collision_model.hpp>

namespace lbm::collision {

    template <velocity::VelocitySet VS, typename EQ, typename OP>
    auto makeCollisionModel(EQ eq, OP op){
        return CollisionModel<VS, EQ, OP>{std::move(eq), std::move(op)};
    }
    
} // namespace lbm::collision