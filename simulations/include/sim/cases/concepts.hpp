#pragma once

#include <lbm/velocity/concepts.hpp>

#include <sim/setup/run_settings.hpp>
#include <sim/setup/physics.hpp>
#include <sim/setup/lattice_instance_params.hpp>


namespace sim::cases {

    template <typename T, typename VS, typename S>
    concept MonophaseInstance =
        lbm::velocity::VelocitySet<VS> &&
        requires(
            T t, const setup::Physics<VS::D>& physics, const S& settings,
            const setup::LatticeInstanceParams& params
        ) {
            t(physics, settings, params, [](auto&, auto&){});
        };


    template <typename T, typename VS>
    concept UnsteadyMonophaseInstance =
        lbm::velocity::VelocitySet<VS> &&
        requires(T t, const setup::Physics<VS::D>& physics, const setup::LatticeInstanceParams& params) {
            t(physics, params, [](auto&, auto&){});
        };

} // namespace sim::cases