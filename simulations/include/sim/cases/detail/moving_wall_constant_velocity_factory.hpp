#pragma once

#include <cstddef>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/utils/constant_direction_vector_field.hpp>

#include <sim/utils/resolve_axis.hpp>

namespace sim::cases::detail {

    template <lbm::velocity::VelocitySet VS, std::size_t WallAxis>
    [[nodiscard]] auto makeMovingWallConstantVelocity(lbm::Real u_wall) noexcept {
        constexpr std::size_t flow_axis = utils::resolveAxis<WallAxis>();
        return lbm::utils::constantDirectionVectorField<VS::D, flow_axis>(u_wall);
    }

} // namespace sim::cases::detail