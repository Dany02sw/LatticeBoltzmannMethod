#pragma once

#include <cstddef>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/forcing/concepts.hpp>
#include <lbm/forcing/traits.hpp>

#include <sim/features/poiseuille.hpp>
#include <sim/forcing/detail/make_directional_forcing.hpp>


namespace sim::forcing {

    template<lbm::velocity::VelocitySet VS, std::size_t FlowAxis, features::PoiseuilleKind PK, typename ForcingFactory>
    [[nodiscard]] constexpr auto makePoiseuilleForcing(
        ForcingFactory&& make_forcing_scheme,
        lbm::Real nu, lbm::Real rho_0, lbm::Real channel_amplitude, lbm::Real max_u
    ) noexcept {
        features::assertPoiseuilleDim<PK, VS::D>();
        return detail::makeDirectionalForcing<VS, FlowAxis>(
            std::forward<ForcingFactory>(make_forcing_scheme),
            features::poiseuilleBodyForce<PK>(nu, rho_0, channel_amplitude, max_u)
        );
    }

} // namespace sim::forcing