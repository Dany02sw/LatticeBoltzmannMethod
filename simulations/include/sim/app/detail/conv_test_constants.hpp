#pragma once

#include <cstddef>

#include <lbm/types.hpp>

#include <sim/setup/physics.hpp>
#include <sim/setup/run_settings.hpp>
#include <sim/setup/lattice_instance_params.hpp>
#include <sim/app/detail/default_run_setups.hpp>
#include <sim/constants/constants.hpp>

namespace sim::app::detail {

    template <lbm::Dim D>
    inline constexpr setup::Physics<D> conv_test_physics{ .Re = lbm::Real(6.4) };

    inline constexpr lbm::Iteration conv_test_max_it_base      = lbm::Iteration(1e6);
    inline constexpr lbm::Real      conv_test_damping_exponent = lbm::Real(1e-1);

    template <std::size_t N>
    inline constexpr lbm::Real conv_test_target_phase = constants::real_pi * (lbm::Real(2) * N + lbm::Real(0.25));

    inline constexpr setup::SteadyStateRunSettings conv_test_rates_settings = defaultSteadyStateRunSettings(lbm::Real(1e-9));
    inline constexpr setup::SteadyStateRunSettings conv_test_exact_settings = defaultSteadyStateRunSettings(lbm::Real(5e-13));

} // namespace sim::app::detail