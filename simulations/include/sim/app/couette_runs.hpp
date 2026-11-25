#pragma once

#include <cstddef>

#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/layout/cartesian_layout.hpp>

#include <sim/setup/run_settings.hpp>
#include <sim/setup/physics.hpp>
#include <sim/setup/lattice_instance_params.hpp>
#include <sim/cases/couette.hpp>
#include <sim/runners/run_forward_steady_state.hpp>
#include <sim/runners/run_convergence_tests_main.hpp>
#include <sim/validation/convergence_test_traits_concepts.hpp>
#include <sim/validation/runners/run_monophase_convergence_test.hpp>
#include <sim/app/detail/conv_test_constants.hpp>
#include <sim/app/detail/forward_run_constants.hpp>
#include <sim/app/detail/conv_test_traits.hpp>


namespace sim::app {
    
    template <lbm::velocity::VelocitySet VS, validation::ConvergenceTestTraits Traits>
    auto runCouetteConvergenceTest(
        setup::Physics<VS::D>         physics     = detail::conv_test_physics<VS::D>,
        setup::SteadyStateRunSettings settings    = detail::conv_test_exact_settings,
        lbm::Iteration                max_it_base = detail::conv_test_max_it_base
    ) {  
        using L = lbm::grid::CartesianLayout<VS::D>;
        constexpr std::size_t WallAxisIdx = 1;
        return validation::runMonophaseConvergenceTest<VS, Traits>(
            physics, settings, max_it_base,
            cases::CouetteRefinementStepFactory<VS, L, WallAxisIdx, Traits>{}
        );
    }

    
    template <lbm::velocity::VelocitySet VS>
    auto runCouetteTests() {
        return runners::runConvergenceTestsMain(
            []{ return runCouetteConvergenceTest<VS, detail::GridTestTraits<lbm::Coord(4)>>(); },
            []{ return runCouetteConvergenceTest<VS, detail::MachTestTraits>(); }
        );
    }


    template <lbm::velocity::VelocitySet VS>
    void runCouetteForward(
        setup::Physics<VS::D>         physics    = detail::forward_run_physics<VS::D>,
        setup::SteadyStateRunSettings settings   = detail::forward_run_settings,
        setup::LatticeRunParams       run_params = detail::forwardRunParams<VS::D>()
    ) {
        using L = lbm::grid::CartesianLayout<VS::D>;
        constexpr std::size_t WallAxisIdx = 1;
        runners::runForwardSteadyState<VS>(
            physics, settings, run_params,
            cases::WithCouetteInstance<VS, L, WallAxisIdx>{},
            "couette"
        );
    }

} // namespace sim::app