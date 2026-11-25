#pragma once

#include <cstddef>

#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/layout/cartesian_layout.hpp>

#include <sim/setup/run_settings.hpp>
#include <sim/setup/physics.hpp>
#include <sim/setup/lattice_instance_params.hpp>
#include <sim/cases/lid_cavity.hpp>
#include <sim/runners/run_forward.hpp>
#include <sim/io/results_path.hpp>


namespace sim::app {

    struct LidCavitySetup{
        lbm::Real  Re;
        lbm::Coord n;
        lbm::Real  tol;
    };

    enum class LidCavityCase{ Re10, Re100, Re400, Re1000, Re4000, Re10000, Count };

    inline constexpr std::array<LidCavitySetup, 6> lid_cavity_setups{{
        { .Re = 10,    .n = 128,  .tol = 1e-8 },
        { .Re = 100,   .n = 128,  .tol = 1e-8 },
        { .Re = 400,   .n = 256,  .tol = 1e-7 },
        { .Re = 1000,  .n = 256,  .tol = 1e-7 },
        { .Re = 4000,  .n = 512,  .tol = 1e-6 },
        { .Re = 10000, .n = 1024, .tol = 1e-5 }
    }};
    static_assert(lid_cavity_setups.size() == static_cast<std::size_t>(LidCavityCase::Count));

    [[nodiscard]] constexpr const LidCavitySetup& lidCavitySetup(LidCavityCase c) noexcept {
        return lid_cavity_setups[std::size_t(c)];
    }


    template <lbm::velocity::VelocitySet VS>
    void runLidCavityForward(
        setup::Physics<VS::D> physics,
        setup::SteadyStateRunSettings settings,
        setup::LatticeRunParams run_params
    ) {
        using L = lbm::grid::CartesianLayout<VS::D>;
        constexpr std::size_t WallAxisIdx = 1;
        const std::filesystem::path path = io::resultsPath("lid_cavity", run_params.n, physics.Re, "vti");
        runners::forwardSteadyState<VS>(
            physics, settings, run_params,
            cases::WithLidCavityInstance<VS, L, WallAxisIdx>{},
            path.string()
        );
    }


    template <lbm::velocity::VelocitySet VS>
    void runLidCavityForward(LidCavityCase c) {
        const LidCavitySetup& lid_cavity_setup = lidCavitySetup(c);
        runLidCavityForward<VS>(
            setup::Physics<VS::D>{ .Re = lid_cavity_setup.Re },
            setup::SteadyStateRunSettings{ .tol = lid_cavity_setup.tol, .check_every = lbm::Iteration(1e3), .log_every = lbm::Iteration(1e3) },
            setup::LatticeRunParams{ .n = lid_cavity_setup.n, .u = 1e-1, .max_it = lbm::Iteration(2e5) }
        );
    }


    template <lbm::velocity::VelocitySet VS>
    void runLidCavitySuite() {
        for (std::size_t i = 0; i < lid_cavity_setups.size(); ++i)
            runLidCavityForward<VS>(static_cast<LidCavityCase>(i));
    }

} // namespace sim::app