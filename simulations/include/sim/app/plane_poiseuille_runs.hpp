#pragma once

#include <cstddef>

#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/layout/cartesian_layout.hpp>
#include <lbm/postprocess/errors/error_series.hpp>

#include <sim/setup/run_settings.hpp>
#include <sim/setup/physics.hpp>
#include <sim/setup/lattice_instance_params.hpp>
#include <sim/cases/plane_poiseuille.hpp>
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
    auto runPlanePoiseuilleConvergenceTest(
        setup::Physics<VS::D> physics          = detail::conv_test_physics<VS::D>,
        setup::SteadyStateRunSettings settings = detail::conv_test_rates_settings,
        lbm::Iteration max_it_base             = detail::conv_test_max_it_base
    ) {  
        using L = lbm::grid::CartesianLayout<VS::D>;
        constexpr std::size_t WallAxisIdx = 1;
        return validation::runMonophaseConvergenceTest<VS, Traits>(
            physics, settings, max_it_base,
            cases::PlanePoiseuilleRefinementStepFactory<VS, L, WallAxisIdx, Traits>{}
        );
    }

    
    template <lbm::velocity::VelocitySet VS>
    auto runPlanePoiseuilleGridConvergenceTest() {
        using GridTestTraits = sim::validation::TestTraits<
            sim::validation::ConvergenceKind::GridRefinement,
            sim::validation::RefinementsRange<1, 5>,
            sim::validation::RefinementsTraits<lbm::Coord(2), lbm::Coord(2), lbm::Real(1e-2)>
        >;
        return runPlanePoiseuilleConvergenceTest<VS, GridTestTraits>();
    }

    template <lbm::velocity::VelocitySet VS>
    auto runPlanePoiseuilleMachConvergenceTest() {
        using MachTestTraits = sim::validation::TestTraits<
            sim::validation::ConvergenceKind::MachNumber,
            sim::validation::RefinementsRange<3, 6>,
            sim::validation::RefinementsTraits<lbm::Real(1e-2), lbm::Real(0.5), lbm::Coord(32)>
        >;
        return runPlanePoiseuilleConvergenceTest<VS, MachTestTraits>();
    }

    template <lbm::velocity::VelocitySet VS>
    auto runPlanePoiseuilleTests() {
        return runners::runConvergenceTestsMain(
            []{ return runPlanePoiseuilleGridConvergenceTest<VS>(); },
            []{ return runPlanePoiseuilleMachConvergenceTest<VS>(); }
        );
    }



    template <lbm::velocity::VelocitySet VS>
    void runPlanePoiseuilleForward(
        setup::Physics<VS::D>         physics    = detail::conv_test_physics<VS::D>,
        setup::SteadyStateRunSettings settings   = detail::forward_run_settings,
        setup::LatticeRunParams       run_params = detail::forward_run_params<VS::D>
    ) {
        using L = lbm::grid::CartesianLayout<VS::D>;
        constexpr std::size_t WallAxisIdx = 1;
        const std::filesystem::path path = io::vtiResultsPath<VS::D>("plane_poiseuille", run_params.n, physics.Re);
        runners::forwardSteadyState<VS>(
            physics, settings, run_params,
            cases::WithPlanePoiseuilleInstance<VS, L, WallAxisIdx>{},
            path.string()
        );
    }

} // namespace sim::app