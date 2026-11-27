#pragma once

#include <span>

#include <lbm/types.hpp>
#include <lbm/moments/macro_state.hpp>
#include <lbm/moments/moments.hpp>
#include <lbm/moments/compute_moments.hpp>
#include <lbm/velocity/concepts.hpp>
#include <tbx/linalg/operators/elementwise/product.hpp>

namespace lbm::moments {
    
    template <velocity::VelocitySet VS>
    [[nodiscard]] constexpr MacroState<VS::D> computeMacroState(std::span<const Real, VS::Q> f) noexcept {
        using tbx::linalg::operator*;
        const Moments<VS::D> m  = computeMoments<VS>(f);
        const Real one_over_rho = Real(1) / m.rho;
        return { .rho = m.rho, .one_over_rho = one_over_rho, .u = one_over_rho * m.j };
    }

 
} // namespace lbm::moments