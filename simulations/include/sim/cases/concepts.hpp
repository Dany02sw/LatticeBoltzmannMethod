#pragma once

#include <lbm/velocity/concepts.hpp>

#include <sim/physics.hpp>
#include <sim/lattice_instance_params.hpp>
#include <sim/steady_state_run_settings.hpp>


namespace sim::cases {

    template <typename T, typename VS>
    concept MonophaseInstanceObject =
        lbm::velocity::VelocitySet<VS> &&
        requires(
            T t, const Physics<VS::D>& physics, const SteadyStateRunSettings& settings,
            const LatticeInstanceParams& params
        ) {
            t(physics, settings, params, [](auto&, auto&){});
        };

} // namespace sim::cases