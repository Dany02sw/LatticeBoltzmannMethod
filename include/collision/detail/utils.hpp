#pragma once

#include "../../grids/grids.hpp"
#include "../../velocity_sets/velocity_validation.hpp"

namespace lbm::collision {
    
    using namespace lbm;
    
    template <velocity::VelocitySet VS, grid::Grid1D G>
    auto computeMoments(const G& g, int idx){
        double rho = 0.0;
        double u   = 0.0;
        for(int q = 0; q < VS::Q; ++Q){
            rho += g.f(idx, q);
            u   += g.f(idx, q)*VS::cx[q];
        }
        u /= rho;
        return std::pair{rho, u};
    }
    
} /* lbm::collision */