#pragma once

#include <lbm/types.hpp>
#include <sim/setup/physics.hpp>
#include <sim/setup/run_settings.hpp>
#include <sim/setup/lattice_instance_params.hpp>

namespace sim::app::detail {

    template <lbm::Dim D>
    inline constexpr setup::Physics<D> conv_test_physics{ .Re = lbm::Real(6.4), .rho_0 = lbm::Real(1) };

    inline constexpr lbm::Iteration conv_test_max_it_base = lbm::Iteration(1e6);

    [[nodiscard]] constexpr setup::SteadyStateRunSettings defaultRunSettings(lbm::Real tol) noexcept {
        return setup::SteadyStateRunSettings{
            .tol = tol, .check_every = lbm::Iteration(1e4), .log_every = lbm::Iteration(1e4)
        };
    }

    inline constexpr setup::SteadyStateRunSettings conv_test_rates_settings = defaultRunSettings(lbm::Real(1e-9));
    inline constexpr setup::SteadyStateRunSettings conv_test_exact_settings = defaultRunSettings(lbm::Real(1e-12));
    inline constexpr setup::SteadyStateRunSettings forward_run_settings     = defaultRunSettings(lbm::Real(1e-13));

    template <lbm::Dim D> inline constexpr setup::LatticeRunParams forward_run_params{};

    template <> inline constexpr setup::LatticeRunParams forward_run_params<2> = {
        .n = lbm::Coord(128), .u = lbm::Real(1e-1), .max_it = lbm::Iteration(1e6)
    };

    template <> inline constexpr setup::LatticeRunParams forward_run_params<3> = {
        .n = lbm::Coord(64), .u = lbm::Real(1e-1), .max_it = lbm::Iteration(1e6)
    };


} // namespace sim::app::detail