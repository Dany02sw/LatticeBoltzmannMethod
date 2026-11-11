#pragma once

#include <cstddef>

#include <lbm/velocity/concepts.hpp>
#include <lbm/forcing/concepts.hpp>
#include <lbm/forcing/traits.hpp>


namespace sim::forcing {

    template<lbm::velocity::VelocitySet VS, lbm::forcing::ActiveForcingScheme<VS> FS, std::size_t FlowAxis>
    [[nodiscard]] auto makePoiseuilleForcing(
        lbm::Real nu, lbm::Real rho_0,
        lbm::Real channel_amplitude, lbm::Real max_u
    ) noexcept {
        static_assert(VS::D >= 2, "Poiseuille flow is only valide for D >= 2!");
        lbm::Field<VS::D> f{};
        f[FlowAxis] = lbm::Real(8) * rho_0 * nu * max_u / (channel_amplitude * channel_amplitude);
        auto lambda_f = [=] (lbm::Index) noexcept { return f; };
        return FS{lambda_f};
    }

} // namespace sim::forcing