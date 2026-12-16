#pragma once

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>

#include <sim/app/detail/run_kind.hpp>
#include <sim/app/detail/default_run_setups.hpp>
#include <sim/app/detail/default_template_parameters.hpp>
#include <sim/app/taylor_green_vortex_runs.hpp>
#include <sim/setup/physics.hpp>
#include <sim/setup/lattice_instance_params.hpp>

namespace sim::app {

    namespace detail {
    
        inline constexpr setup::Physics<3> tgv3d_benchmark_physics{ .Re = lbm::Real(1600) };
        inline constexpr lbm::Iteration    tgv3d_benchmark_save_every = lbm::Iteration(1e1);

        [[nodiscard]] constexpr setup::LatticeRunParams tgv3dBenchmarkRunParams() noexcept {
            return defaultForwardRunParams<3, RunKind::Unsteady>(lbm::Coord(128));
        }
    
    } // namespace detail

    template <lbm::velocity::VelocitySet VS, lbm::grid::Layout<VS::D> L = detail::DefaultLayout<VS::D>>
        requires (VS::D == 3)
    void runTaylorGreenVortex3DBenchmark(
        setup::Physics<3>       physics    = detail::tgv3d_benchmark_physics,
        lbm::Iteration          save_every = detail::tgv3d_benchmark_save_every,
        setup::LatticeRunParams run_params = detail::tgv3dBenchmarkRunParams()
    ) {
        runTaylorGreenVortexForward<VS, L>(physics, save_every, run_params);
    }

} // namespace sim::app