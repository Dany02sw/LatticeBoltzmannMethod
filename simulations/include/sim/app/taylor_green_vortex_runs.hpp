#pragma once

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>

#include <sim/setup/run_settings.hpp>
#include <sim/setup/physics.hpp>
#include <sim/setup/lattice_instance_params.hpp>
#include <sim/cases/taylor_green_vortex.hpp>
#include <sim/features/acoustic_wave.hpp>
#include <sim/runners/run_forward_unsteady.hpp>
#include <sim/runners/run_convergence_tests_main.hpp>
#include <sim/validation/convergence_test_traits_concepts.hpp>
#include <sim/validation/runners/run_monophase_convergence_test.hpp>
#include <sim/app/detail/conv_test_constants.hpp>
#include <sim/app/detail/forward_run_constants.hpp>
#include <sim/app/detail/run_convergence_tests_generic.hpp>
#include <sim/app/detail/run_kind.hpp>
#include <sim/app/detail/calibrate_max_it_base.hpp>
#include <sim/app/detail/default_template_parameters.hpp>
#include <sim/features/taylor_green_vortex.hpp>


namespace sim::app {

    struct TaylorGreenVortexConvergenceTest{
        template <
            lbm::velocity::VelocitySet VS, validation::ConvergenceTestTraits Traits,
            lbm::grid::Layout<VS::D> L = detail::DefaultLayout<VS::D>
        >
        auto run(
            setup::Physics<VS::D> physics         = detail::conv_test_physics<VS::D>,
            lbm::Real             target_exponent = detail::conv_test_damping_exponent
        ) {
            const lbm::Iteration max_it_base = detail::calibrateMaxItBase<Traits>(
                physics.Re, target_exponent,
                [] (lbm::Real nu, lbm::Real k) { return features::tgvVelocityDampingRate(nu, k); }
            );
            return validation::runMonophaseConvergenceTest<VS, Traits>(
                physics, setup::NoRunSettings{}, max_it_base,
                cases::TaylorGreenVortexRefinementStepFactory<VS, L, Traits>{}
            );
        }
    };

    
    template <lbm::velocity::VelocitySet VS>
    auto runTaylorGreenVortexTests() {
        return detail::runDefaultConvergenceTestsGeneric<VS, TaylorGreenVortexConvergenceTest, lbm::Coord(4)>();
    }


    template <lbm::velocity::VelocitySet VS, lbm::grid::Layout<VS::D> L = detail::DefaultLayout<VS::D>>
    void runTaylorGreenVortexForward(
        setup::Physics<VS::D>   physics    = detail::forward_run_physics<VS::D>,
        lbm::Iteration          save_every = detail::forward_unsteady_save_every,
        setup::LatticeRunParams run_params = detail::forwardRunParams<VS::D, detail::RunKind::Unsteady>()
    ) {
        runners::runForwardUnsteady<VS, L>(
            physics, save_every, run_params,
            cases::WithTaylorGreenVortexInstance<VS, L>{},
            "taylor_green_vortex"
        );
    }

} // namespace sim::app