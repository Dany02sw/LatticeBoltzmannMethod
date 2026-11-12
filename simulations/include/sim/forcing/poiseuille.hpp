#pragma once

#include <cstddef>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/forcing/concepts.hpp>
#include <lbm/forcing/traits.hpp>

#include <sim/features/poiseuille.hpp>


namespace sim::forcing {

    template<lbm::velocity::VelocitySet VS, std::size_t FlowAxis, features::PoiseuilleKind PK, typename ForcingFactory>
    [[nodiscard]] constexpr auto makePoiseuilleForcing(
        ForcingFactory&& make_forcing_scheme,
        lbm::Real nu, lbm::Real rho_0, lbm::Real channel_amplitude, lbm::Real max_u
    ) noexcept {
        features::assertPoiseuilleDim<PK, VS::D>();
        lbm::Field<VS::D> f{};
        f[FlowAxis] = features::PoiseuilleForcingTraits<PK>::forcing_coeff * rho_0 * nu * max_u / (channel_amplitude * channel_amplitude);
        auto forcing_scheme = std::forward<ForcingFactory>(make_forcing_scheme)([=] (lbm::Index) noexcept { return f; });
        static_assert(lbm::forcing::ActiveForcingScheme<decltype(forcing_scheme), VS>, "ForcingFactory must produce an ActiveForcingScheme!");
        return forcing_scheme;
    }

} // namespace sim::forcing