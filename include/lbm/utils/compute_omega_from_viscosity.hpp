#pragma once

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/velocity/hermite_constants.hpp>

namespace lbm::utils {

    template <velocity::VelocitySet VS>
    [[nodiscard]] constexpr Real computeOmegaFromViscosity(Real nu) noexcept {
        using k = velocity::HermiteConstants<VS>;
        const Real tau = k::one_over_cs2 * nu + k::one_half;
        return k::one / tau;
    }

} // namespace lbm::utils