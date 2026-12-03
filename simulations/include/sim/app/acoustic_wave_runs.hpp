#pragma once

#include <cstddef>
#include <cmath>

#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/layout/cartesian_layout.hpp>

#include <sim/setup/run_settings.hpp>
#include <sim/setup/physics.hpp>
#include <sim/setup/lattice_instance_params.hpp>
#include <sim/cases/acoustic_wave.hpp>
#include <sim/runners/run_forward_unsteady.hpp>
#include <sim/runners/run_convergence_tests_main.hpp>
#include <sim/validation/convergence_test_traits_concepts.hpp>
#include <sim/validation/runners/run_monophase_convergence_test.hpp>
#include <sim/validation/descriptors/time_scale_kind.hpp>
#include <sim/app/detail/conv_test_constants.hpp>
#include <sim/app/detail/forward_run_constants.hpp>
#include <sim/app/detail/run_convergence_tests_generic.hpp>
#include <sim/app/detail/run_kind.hpp>
#include <sim/app/detail/calibrate_max_it_base.hpp>
#include <sim/features/acoustic_wave.hpp>


namespace sim::app {

    struct AcousticWaveConvergenceTest{
        template <lbm::velocity::VelocitySet VS, validation::ConvergenceTestTraits Traits, std::size_t N = 1>
        auto run(
            setup::Physics<VS::D> physics      = detail::conv_test_physics<VS::D>,
            lbm::Real             target_phase = detail::conv_test_target_phase<N>,
            lbm::Real             delta_rho    = lbm::Real(1e-3)
        ) {  
            using L = lbm::grid::CartesianLayout<VS::D>;
            constexpr std::size_t WaveAxis = 0;
            const lbm::Iteration max_it_base = detail::calibrateMaxItBase<Traits>(
                physics.Re, target_phase,
                [cs = std::sqrt(VS::CS2)](lbm::Real, lbm::Real k) { return features::waveAngularFrequency(cs, k); }
            );
            return validation::runMonophaseConvergenceTest<VS, Traits>(
                physics, setup::NoRunSettings{}, max_it_base,
                cases::AcousticWaveRefinementStepFactory<VS, L, WaveAxis, Traits>{delta_rho}
            );
        }
    };

    
    template <lbm::velocity::VelocitySet VS>
    auto runAcousticWaveTests() {
        return detail::runConvergenceTestsGeneric<
            VS, AcousticWaveConvergenceTest, detail::GridTestTraits<lbm::Coord(32), validation::TimeScaleKind::Wave> 
        >();
    }


    template <lbm::velocity::VelocitySet VS>
    void runAcousticWaveForward(
        setup::Physics<VS::D>   physics    = detail::forward_run_physics<VS::D>,
        lbm::Iteration          save_every = detail::forward_unsteady_save_every,
        setup::LatticeRunParams run_params = detail::forwardRunParams<VS::D, detail::RunKind::Unsteady>(),
        lbm::Real               delta_rho  = lbm::Real(1e-3)
    ) {
        using L = lbm::grid::CartesianLayout<VS::D>;
        constexpr std::size_t WaveAxis = 0;
        runners::runForwardUnsteady<VS, L>(
            physics, save_every, run_params,
            cases::WithAcousticWaveInstance<VS, L, WaveAxis>{delta_rho},
            "acoustic_wave"
        );
    }

} // namespace sim::app