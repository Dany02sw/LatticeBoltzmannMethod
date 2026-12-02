#pragma once

#include <lbm/types.hpp>
#include <sim/setup/physics.hpp>
#include <sim/setup/run_settings.hpp>
#include <sim/setup/lattice_instance_params.hpp>
#include <sim/app/detail/default_run_setups.hpp>
#include <sim/app/detail/run_kind.hpp>

namespace sim::app::detail {

    template <lbm::Dim D>
    inline constexpr setup::Physics<D> forward_run_physics{ .Re = lbm::Real(10) };

    inline constexpr setup::SteadyStateRunSettings forward_steady_state_run_settings = defaultSteadyStateRunSettings(lbm::Real(1e-13));
    inline constexpr lbm::Iteration                forward_unsteady_save_every       = lbm::Iteration(1e1);

    template <lbm::Dim D, RunKind RK>
    [[nodiscard]] constexpr setup::LatticeRunParams forwardRunParams() noexcept {
        if constexpr (D == 1)
            return defaultForwardRunParams<D, RK>(lbm::Coord(256));
        if constexpr (D == 2)
            return defaultForwardRunParams<D, RK>(lbm::Coord(128));
        else if constexpr (D == 3)
            return defaultForwardRunParams<D, RK>(lbm::Coord(64));
        else
            static_assert(D >= 1 || D <= 3, "forwardRunParams: unsupported dimension");
    }

} // namespace sim::app::detail