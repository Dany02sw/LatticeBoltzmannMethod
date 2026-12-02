#pragma once

#include <lbm/types.hpp>
#include <sim/setup/physics.hpp>
#include <sim/setup/run_settings.hpp>
#include <sim/setup/lattice_instance_params.hpp>
#include <sim/app/detail/run_kind.hpp>


namespace sim::app::detail {

    [[nodiscard]] constexpr setup::SteadyStateRunSettings defaultSteadyStateRunSettings(lbm::Real tol) noexcept {
        return setup::SteadyStateRunSettings{
            .tol = tol, .check_every = lbm::Iteration(1e4), .log_every = lbm::Iteration(1e4)
        };
    }

    template <lbm::Dim D, RunKind RK>
    [[nodiscard]] constexpr setup::LatticeRunParams defaultForwardRunParams(lbm::Coord n) noexcept {
        lbm::Iteration max_it{};
        if constexpr (RK == RunKind::SteadyState) max_it = lbm::Iteration(1e6);
        else                                      max_it = lbm::Iteration(1e3);
        return setup::LatticeRunParams{ .n = n, .u = lbm::Real(1e-1), .max_it = max_it };
    }

} // namespace sim::app::detail