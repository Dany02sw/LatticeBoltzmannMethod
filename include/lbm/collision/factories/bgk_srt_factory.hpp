#pragma once

#include <utility>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/equilibrium/policies/bgk.hpp>
#include <lbm/collision/operators/srt.hpp>


namespace lbm::collision {

    template <lbm::velocity::VelocitySet VS>
    [[nodiscard]] constexpr auto makeBgkSrt(lbm::Real nu) noexcept {
        return std::pair{lbm::equilibrium::BGK<VS>{}, lbm::collision::SRT<VS>::fromViscosity(nu)};
    }

} // namespace lbm::collision