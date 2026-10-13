#pragma once

#include <concepts>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>

namespace lbm::collision {
    
    template <typename Op, typename VS, typename G>
    concept CollisionOperator = 
        velocity::VelocitySet<VS> && 
        grid::Grid<G>             &&
        requires(Op op, G& g, Index idx, const Populations<VS::Q>& f_eq){
            { op.apply(g, idx, f_eq) } -> std::same_as<void>;
        };
        
} // namespace lbm::collision