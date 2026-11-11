#pragma once

#include <cstddef>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/forcing/concepts.hpp>
#include <lbm/forcing/traits.hpp>

#include <sim/features/poiseuille.hpp>


namespace sim::forcing {

    template<
        lbm::velocity::VelocitySet VS, lbm::forcing::ActiveForcingScheme<VS> FS,
        std::size_t FlowAxis, features::PoiseuilleKind PK
    >
    [[nodiscard]] auto makePoiseuilleForcing(
        lbm::Real nu, lbm::Real rho_0,
        lbm::Real channel_amplitude, lbm::Real max_u
    ) noexcept {
        assertPoiseuilleDim<PK, VS::D>();
        lbm::Field<VS::D> f{};
        f[FlowAxis] = features::PoiseuilleForcingTraits<PK>::coeff * rho_0 * nu * max_u / (channel_amplitude * channel_amplitude);
        auto lambda_f = [=] (lbm::Index) noexcept { return f; };
        return FS{lambda_f};
    }

} // namespace sim::forcing