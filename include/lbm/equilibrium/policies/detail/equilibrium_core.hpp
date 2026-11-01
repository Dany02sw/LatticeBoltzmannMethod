#pragma once

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/velocity/hermite_constants.hpp>

namespace lbm::equilibrium::detail {

    template <velocity::VelocitySet VS>
    [[nodiscard]] constexpr Real equilibriumCore(Real u2_over_2cs2, Real cu) noexcept {
        using HC = velocity::HermiteConstants<VS>;
        return cu * (HC::one_over_cs2 + HC::one_over_two_times_cs4 * cu) - u2_over_2cs2;
    }

} // namespace lbm::equilibrium::detail