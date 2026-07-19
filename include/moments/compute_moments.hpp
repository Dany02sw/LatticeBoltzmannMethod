#pragma once

#include <alias.hpp>
#include <moments/macro_state.hpp>
#include <linalg/linalg.hpp>
#include <grids/validation.hpp>
#include <velocity/validation.hpp>
#include <velocity/utils.hpp>

namespace lbm::moments {

    using linalg::operator+=;
    using linalg::operator*;
    using linalg::operator/=;

    template <velocity::VelocitySet VS, grid::Grid G>
    MacroState<VS::D> computeMoments(const G& g, Index idx){
        
        Real rho{};
        Field<VS::D> u{};

        for(PopIndex q = 0; q < VS::Q; ++q){
            const Direction<VS::D> cq = velocity::velocityVector<VS>(q);
            const Real             fq = g.f(idx, q);

            rho += fq;
            u   += fq*cq;
        }

        u /= rho;

        return {rho, u};
    }

} // namespace lbm::moments