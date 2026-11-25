#pragma once

#include <cstddef>

#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/layout/cartesian_layout.hpp>

#include <sim/setup/run_settings.hpp>
#include <sim/setup/physics.hpp>
#include <sim/setup/lattice_instance_params.hpp>
#include <sim/cases/duct.hpp>
#include <sim/validation/convergence_test_traits_concepts.hpp>
#include <sim/validation/runners/run_monophase_convergence_test.hpp>
#include <sim/validation/descriptors/convergence_kind.hpp>
#include <sim/validation/descriptors/refinements_descriptors.hpp>
#include <sim/runners/run_forward.hpp>
#include <sim/runners/run_convergence_tests_main.hpp>
#include <sim/io/results_path.hpp>
#include <sim/app/detail/conv_test_constants.hpp>


namespace sim::app {

    template <lbm::velocity::VelocitySet VS, validation::ConvergenceTestTraits Traits>
    auto runDuctConvergenceTest(
        setup::Physics<VS::D> physics          = detail::conv_test_physics<VS::D>,
        setup::SteadyStateRunSettings settings = detail::conv_test_rates_settings,
        lbm::Iteration max_it_base             = detail::conv_test_max_it_base
    ) {  
        using L = lbm::grid::CartesianLayout<VS::D>;
        constexpr std::size_t FlowAxis = 0;
        constexpr std::size_t CoshAxis = 1;
        constexpr std::size_t NTerms   = 50;
        return validation::runMonophaseConvergenceTest<VS, Traits>(
            physics, settings, max_it_base,
            cases::DuctRefinementStepFactory<VS, L, FlowAxis, CoshAxis, NTerms, Traits>{}
        );
    }


    template <lbm::velocity::VelocitySet VS>
    auto runDuctGridConvergenceTest() {
        using GridTestTraits = sim::validation::TestTraits<
            sim::validation::ConvergenceKind::GridRefinement,
            sim::validation::RefinementsRange<1, 5>,
            sim::validation::RefinementsTraits<lbm::Coord(2), lbm::Coord(2), lbm::Real(1e-2)>
        >;
        return runDuctConvergenceTest<VS, GridTestTraits>();
    }

    template <lbm::velocity::VelocitySet VS>
    auto runDuctMachConvergenceTest() {
        using MachTestTraits = sim::validation::TestTraits<
            sim::validation::ConvergenceKind::MachNumber,
            sim::validation::RefinementsRange<3, 6>,
            sim::validation::RefinementsTraits<lbm::Real(1e-2), lbm::Real(0.5), lbm::Coord(32)>
        >;
        return runDuctConvergenceTest<VS, MachTestTraits>();
    }

    template <lbm::velocity::VelocitySet VS>
    auto runDuctTests() {
        return runners::runConvergenceTestsMain(
            []{ return runDuctGridConvergenceTest<VS>(); },
            []{ return runDuctMachConvergenceTest<VS>(); }
        );
    }



    template <lbm::velocity::VelocitySet VS>
    void runDuctForward(
        setup::Physics<VS::D>         physics    = detail::conv_test_physics<VS::D>,
        setup::SteadyStateRunSettings settings   = detail::forward_run_settings,
        setup::LatticeRunParams       run_params = detail::forward_run_params<VS::D>
    ) {
        using L = lbm::grid::CartesianLayout<VS::D>;
        constexpr std::size_t FlowAxis = 0;
        constexpr std::size_t NTerms   = 50;
        const std::filesystem::path path = io::vtiResultsPath<VS::D>("duct", run_params.n, physics.Re);
        runners::forwardSteadyState<VS>(
            physics, settings, run_params,
            cases::WithDuctInstance<VS, L, FlowAxis, NTerms>{},
            path.string()
        );
    } 

} // namespace sim::app