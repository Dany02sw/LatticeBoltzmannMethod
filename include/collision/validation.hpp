#pragma once

#include <concepts>

#include <alias.hpp>
#include <velocity/validation.hpp>
#include <grids/grids.hpp>

namespace lbm::collision {
    
    template <typename OP, typename VS, typename G>
    concept CollisionOperator = 
        velocity::VelocitySet<VS> && 
        grid::Grid<G>             &&
        requires(OP& op, G& g, Index idx, const Populations<VS::Q>& f_eq){
            { op.apply(g, idx, f_eq) } -> std::same_as<void>;
        };
        
} // namespace lbm::collision