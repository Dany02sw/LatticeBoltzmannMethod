#pragma once

#include <cstddef>

#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/layout/cartesian_layout.hpp>

#include <sim/setup/run_settings.hpp>
#include <sim/setup/physics.hpp>
#include <sim/setup/lattice_instance_params.hpp>
#include <sim/cases/acoustic_wave.hpp>
#include <sim/features/acoustic_wave.hpp>
#include <sim/runners/run_forward_unsteady.hpp>
#include <sim/runners/run_convergence_tests_main.hpp>
#include <sim/validation/convergence_test_traits_concepts.hpp>
#include <sim/validation/runners/run_monophase_convergence_test.hpp>
#include <sim/app/detail/conv_test_constants.hpp>
#include <sim/app/detail/forward_run_constants.hpp>
#include <sim/app/detail/run_convergence_tests_generic.hpp>

namespace sim::app {

    struct AcousticWaveConvergenceTest{
        template <lbm::velocity::VelocitySet VS, validation::ConvergenceTestTraits Traits>
        auto run(
            setup::Physics<VS::D> physics     = detail::conv_test_physics<VS::D>,
            lbm::Iteration        max_it_base = detail::conv_test_max_it_base,
            lbm::Real             delta_rho   = lbm::Real(1e-3)
        ) {  
            using L = lbm::grid::CartesianLayout<VS::D>;
            constexpr std::size_t WaveAxis = 0;
            return validation::runMonophaseConvergenceTest<VS, Traits>(
                physics, setup::NoRunSettings{}, max_it_base,
                cases::AcousticWaveRefinementStepFactory<VS, L, WaveAxis, Traits>{delta_rho}
            );
        }
    };

    
    template <lbm::velocity::VelocitySet VS>
    auto runAcousticWaveTests() {
        return detail::runConvergenceTestsGeneric<VS, AcousticWaveConvergenceTest, lbm::Coord(2)>();
    }


    template <lbm::velocity::VelocitySet VS>
    void runAcousticWaveForward(
        setup::Physics<VS::D>      physics    = detail::forward_run_physics<VS::D>,
        setup::UnsteadyRunSettings settings   = detail::forward_unsteady_run_settings,
        setup::LatticeRunParams    run_params = detail::forwardRunParams<VS::D>(),
        lbm::Real                  delta_rho  = lbm::Real(1e-3)
    ) {
        using L = lbm::grid::CartesianLayout<VS::D>;
        constexpr std::size_t WaveAxis = 0;
        runners::runForwardUnsteady<VS, L>(
            physics, settings, run_params,
            cases::WithAcousticWaveInstance<VS, L, WaveAxis>{delta_rho},
            "acoustic_wave"
        );
    }

} // namespace sim::app