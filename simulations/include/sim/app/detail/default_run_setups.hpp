#pragma once

#include <lbm/types.hpp>
#include <sim/setup/physics.hpp>
#include <sim/setup/run_settings.hpp>
#include <sim/setup/lattice_instance_params.hpp>

namespace sim::app::detail {

    [[nodiscard]] constexpr setup::SteadyStateRunSettings defaultSteadyStateRunSettings(lbm::Real tol) noexcept {
        return setup::SteadyStateRunSettings{
            .tol = tol, .check_every = lbm::Iteration(1e4), .log_every = lbm::Iteration(1e4)
        };
    }

    template <lbm::Dim D>
    [[nodiscard]] constexpr setup::LatticeRunParams defaultForwardRunParams(lbm::Coord n) noexcept {
        return setup::LatticeRunParams{ .n = n, .u = lbm::Real(1e-1), .max_it = lbm::Iteration(1e6) };
    }

} // namespace sim::app::detail