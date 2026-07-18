#pragma once

#include <alias.hpp>
#include <grids/grids.hpp>
#include <velocity/validation.hpp>

namespace lbm::collision {
    
    template <velocity::VelocitySet VS, grid::Grid G>
    auto computeMoments(const G& g, Index idx){
        Real rho = 0.0;
        Field<VS::D> u{0.0};

        for(Index q = 0; q < VS::Q; ++q){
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
    
} // namespace lbm::collision