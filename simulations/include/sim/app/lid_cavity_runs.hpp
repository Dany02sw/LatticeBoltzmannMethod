#pragma once

#include <cstddef>
#include <string_view>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>

#include <sim/setup/run_settings.hpp>
#include <sim/setup/physics.hpp>
#include <sim/setup/lattice_instance_params.hpp>
#include <sim/cases/lid_cavity.hpp>
#include <sim/runners/run_forward_steady_state.hpp>
#include <sim/runners/run_forward_unsteady.hpp>
#include <sim/app/detail/default_template_parameters.hpp>
#include <sim/app/detail/run_suite.hpp>


namespace sim::app {

    struct LidCavitySetup{
        lbm::Real  Re;
        lbm::Coord n;
        lbm::Real  tol;
    };

    enum class LidCavityCase{ Re10, Re100, Re400, Re1000, Re4000, Re10000, Count };

    inline constexpr std::array<LidCavitySetup, 6> lid_cavity_setups{{
        { .Re = 10,    .n = 128,  .tol = 5e-8 },
        { .Re = 100,   .n = 128,  .tol = 1e-6 },
        { .Re = 400,   .n = 256,  .tol = 6e-6 },
        { .Re = 1000,  .n = 256,  .tol = 2e-5 },
        { .Re = 4000,  .n = 512,  .tol = 2e-5 },
        { .Re = 10000, .n = 1024, .tol = 6e-5 }
    }};
    static_assert(lid_cavity_setups.size() == static_cast<std::size_t>(LidCavityCase::Count));

    [[nodiscard]] constexpr const LidCavitySetup& lidCavitySetup(LidCavityCase c) noexcept {
        return lid_cavity_setups[std::size_t(c)];
    }

    inline constexpr std::string_view lid_cavity_tag = "lid_cavity";


    template <
        lbm::velocity::VelocitySet VS,
        lbm::grid::Layout<VS::D> L = detail::DefaultLayout<VS::D>,
        std::size_t WallAxis       = detail::default_wall_axis
    >
    void runLidCavityForward(
        setup::Physics<VS::D> physics,
        setup::SteadyStateRunSettings settings,
        setup::LatticeRunParams run_params
    ) {
        runners::runForwardSteadyState<VS>(
            physics, settings, run_params,
            cases::WithLidCavityInstance<VS, L, WallAxis>{},
            lid_cavity_tag
        );
    }


    template <
        lbm::velocity::VelocitySet VS,
        lbm::grid::Layout<VS::D> L = detail::DefaultLayout<VS::D>,
        std::size_t WallAxis       = detail::default_wall_axis
    >
    void runLidCavityForward(LidCavityCase c) {
        const LidCavitySetup& lid_cavity_setup = lidCavitySetup(c);
        runLidCavityForward<VS, L, WallAxis>(
            setup::Physics<VS::D>{ .Re = lid_cavity_setup.Re },
            setup::SteadyStateRunSettings{ .tol = lid_cavity_setup.tol, .check_every = lbm::Iteration(1e3), .log_every = lbm::Iteration(1e3) },
            setup::LatticeRunParams{ .n = lid_cavity_setup.n, .u = 1e-1, .max_it = lbm::Iteration(3e5) }
        );
    }


    template <
        lbm::velocity::VelocitySet VS,
        lbm::grid::Layout<VS::D> L = detail::DefaultLayout<VS::D>,
        std::size_t WallAxis       = detail::default_wall_axis
    >
    void runLidCavitySuite() {
        detail::runSuite<LidCavityCase>(
            [] (LidCavityCase c) { runLidCavityForward<VS, L, WallAxis>(c); }
        );
    }


    namespace detail {

        // (Re_cr in the order of 1500-2000 in the literature, depends on aspect ratio
        // and exact formulation) - still needs empirical tuning against this solver/resolution.
        template <lbm::Dim D> inline constexpr setup::Physics<D> lid_cavity_unsteady_physics{ .Re = lbm::Real(2000) };

        inline constexpr lbm::Iteration lid_cavity_unsteady_save_every = lbm::Iteration(1e3);

        inline constexpr setup::LatticeRunParams lid_cavity_unsteady_run_params{
            .n = lbm::Coord(128), .u = lbm::Real(1e-1), .max_it = lbm::Iteration(1e5)
        };

    } // namespace detail

    template <
        lbm::velocity::VelocitySet VS,
        lbm::grid::Layout<VS::D> L = detail::DefaultLayout<VS::D>,
        std::size_t WallAxis       = detail::default_wall_axis
    >
    void runLidCavityForwardUnsteady(
        setup::Physics<VS::D>   physics    = detail::lid_cavity_unsteady_physics<VS::D>,
        lbm::Iteration          save_every = detail::lid_cavity_unsteady_save_every,
        setup::LatticeRunParams run_params = detail::lid_cavity_unsteady_run_params
    ) {
        runners::runForwardUnsteady<VS, L>(
            physics, save_every, run_params,
            cases::WithLidCavityInstance<VS, L, WallAxis>{},
            lid_cavity_tag
        );
    }

} // namespace sim::app