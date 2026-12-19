#pragma once

#include <cstddef>

#include <lbm/types.hpp>
#include <lbm/forcing/schemes/guo_forcing.hpp>

#include <sim/features/poiseuille.hpp>
#include <sim/forcing/poiseuille.hpp>
#include <sim/utils/resolve_axis.hpp>
#include <sim/setup/physics.hpp>
#include <sim/setup/lattice_instance_params.hpp>

namespace sim::cases::detail {

    template <lbm::velocity::VelocitySet VS, std::size_t WallAxis>
    [[nodiscard]] auto planePoiseuilleForcingBlock(
        lbm::Real u_max, const setup::Physics<VS::D>& physics, const setup::LatticeInstanceParams& params
    ) {
        constexpr std::size_t flow_axis = utils::resolveAxis<WallAxis>();
        constexpr features::PoiseuilleKind kind = features::PoiseuilleKind::Plane;
        return forcing::makePoiseuilleForcing<VS, flow_axis, kind>(
            lbm::forcing::GuoForcingFactory<VS>{}, params.nu, physics.rho_0, lbm::Real(params.n),
            u_max
        );
    }

} // namespace sim::cases::detail