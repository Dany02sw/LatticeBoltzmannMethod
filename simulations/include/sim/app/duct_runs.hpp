#pragma once

#include <cstddef>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>

#include <sim/setup/run_settings.hpp>
#include <sim/setup/physics.hpp>
#include <sim/setup/lattice_instance_params.hpp>
#include <sim/cases/duct.hpp>
#include <sim/validation/convergence_test_traits_concepts.hpp>
#include <sim/validation/runners/run_monophase_convergence_test.hpp>
#include <sim/runners/run_forward_steady_state.hpp>
#include <sim/runners/run_convergence_tests_main.hpp>
#include <sim/app/detail/conv_test_constants.hpp>
#include <sim/app/detail/forward_run_constants.hpp>
#include <sim/app/detail/run_convergence_tests_generic.hpp>
#include <sim/app/detail/run_kind.hpp>
#include <sim/app/detail/default_template_parameters.hpp>


namespace sim::app {

    struct DuctConvergenceTest{
        template <
            lbm::velocity::VelocitySet VS, validation::ConvergenceTestTraits Traits,
            lbm::grid::Layout<VS::D> L = detail::DefaultLayout<VS::D>,
            std::size_t FlowAxis = detail::default_flow_axis,
            std::size_t CoshAxis = detail::default_wall_axis,
            std::size_t NTerms   = detail::default_fourier_n_terms 
        >
        auto run(
            setup::Physics<VS::D>         physics     = detail::conv_test_physics<VS::D>,
            setup::SteadyStateRunSettings settings    = detail::conv_test_rates_settings,
            lbm::Iteration                max_it_base = detail::conv_test_max_it_base
        ) {
            return validation::runMonophaseConvergenceTest<VS, Traits>(
                physics, settings, max_it_base,
                cases::DuctRefinementStepFactory<VS, L, FlowAxis, CoshAxis, NTerms, Traits>{}
            );
        }
    };

    

    template <lbm::velocity::VelocitySet VS>
    auto runDuctTests() {
        return detail::runDefaultConvergenceTestsGeneric<VS, DuctConvergenceTest>();
    }



    template <
        lbm::velocity::VelocitySet VS,
        lbm::grid::Layout<VS::D> L = detail::DefaultLayout<VS::D>,
        std::size_t FlowAxis = detail::default_flow_axis,
        std::size_t CoshAxis = detail::default_wall_axis,
        std::size_t NTerms   = detail::default_fourier_n_terms 
    >
    void runDuctForward(
        setup::Physics<VS::D>         physics    = detail::forward_run_physics<VS::D>,
        setup::SteadyStateRunSettings settings   = detail::forward_steady_state_run_settings,
        setup::LatticeRunParams       run_params = detail::forwardRunParams<VS::D, detail::RunKind::SteadyState>()
    ) {
        runners::runForwardSteadyState<VS>(
            physics, settings, run_params,
            cases::WithDuctInstance<VS, L, FlowAxis, NTerms>{},
            "duct"
        );
    } 

} // namespace sim::app