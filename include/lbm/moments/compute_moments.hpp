#pragma once

#include <lbm/types.hpp>
#include <lbm/moments/macro_state.hpp>
#include <lbm/linalg/linalg.hpp>
#include <lbm/grids/concepts.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/velocity/utils.hpp>

namespace lbm::moments {

    template <velocity::VelocitySet VS, grid::Grid G>
    [[nodiscard]] MacroState<VS::D> computeMoments(const G& g, Index idx) {

        using linalg::operator+=;
        using linalg::operator*;
        using linalg::operator/=;
        
        Real rho{};
        Field<VS::D> u{};

        for (PopIndex q = 0; q < VS::Q; ++q) {
            const Direction<VS::D> cq = velocity::velocityVector<VS>(q);
            const Real             fq = g.f(idx, q);

            rho += fq;
            u   += fq*cq;
        }

        u /= rho;

        return {rho, u};
    }

} // namespace lbm::moments