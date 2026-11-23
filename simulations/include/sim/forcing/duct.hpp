#pragma once

#include <cstddef>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/forcing/concepts.hpp>
#include <lbm/forcing/traits.hpp>

#include <sim/features/duct.hpp>
#include <sim/forcing/detail/make_directional_forcing.hpp>


namespace sim::forcing {

    template<lbm::velocity::VelocitySet VS, std::size_t FlowAxis, std::size_t NTerms, typename ForcingFactory>
    [[nodiscard]] auto makeDuctForcing(
        ForcingFactory&& make_forcing_scheme,
        lbm::Real nu, lbm::Real rho_0, lbm::Real b, lbm::Real c, lbm::Real max_u
    ) noexcept {
        static_assert(VS::D == 3 && "Duct flow is only defined for D = 3!");
        return detail::makeDirectionalForcing<VS, FlowAxis>(
            std::forward<ForcingFactory>(make_forcing_scheme),
            features::ductBodyForce<NTerms>(nu, rho_0, b, c, max_u)
        );
    }

} // namespace sim::forcing