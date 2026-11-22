#pragma once

#include <utility>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/equilibrium/policies/bgk.hpp>
#include <lbm/collision/operators/trt.hpp>


namespace lbm::collision {

    template <lbm::velocity::VelocitySet VS, MagicNumber MN = MagicNumber::StraightWall>
    [[nodiscard]] constexpr auto makeBgkTrt(lbm::Real nu) noexcept {
        return std::pair{lbm::equilibrium::BGK<VS>{}, lbm::collision::TRT<VS, MN>::fromViscosity(nu)};
    }

} // namespace lbm::collision