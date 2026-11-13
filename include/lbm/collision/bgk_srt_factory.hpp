#pragma once

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/equilibrium/policies/bgk.hpp>
#include <lbm/collision/operators/srt.hpp>
#include <lbm/utils/compute_omega_from_viscosity.hpp>


namespace lbm::collision {

    template <lbm::velocity::VelocitySet VS>
    [[nodiscard]] constexpr auto makeBgkSrt(lbm::Real nu) noexcept {
        const lbm::Real omega  = lbm::utils::computeOmegaFromViscosity<VS>(nu);
        return std::pair{lbm::equilibrium::BGK<VS>{}, lbm::collision::SRT<VS>{omega}};
    }

} // namespace lbm::collision