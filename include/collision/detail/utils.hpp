#pragma once

#include <array>

#include <grids/grids.hpp>
#include <velocity_sets/velocity_validation.hpp>

namespace lbm::collision {
    
    using namespace lbm;
    
    template <velocity::VelocitySet VS, grid::Grid1D G>
    auto computeMoments(const G& g, int idx){
        double rho = 0.0;
        std::array<double, VS::D> u{0.0};

        for(int q = 0; q < VS::Q; ++Q){
            rho  += g.f(idx, q);
            u[0] += g.f(idx, q)*VS::cx[q];
            if constexpr(VS::D >= 2) u[1] += g.f(idx, q)*VS::cy[q];
            if constexpr(VS::D == 3) u[2] += g.f(idx, q)*VS::cz[q];
        }

        u[0] /= rho;
        if constexpr(VS::D >= 2) u[1] /= rho;
        if constexpr(VS::D == 3) u[2] /= rho;

        return std::pair{rho, u};
    }
    
} /* lbm::collision */