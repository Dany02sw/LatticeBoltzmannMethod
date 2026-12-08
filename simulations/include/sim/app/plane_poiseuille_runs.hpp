#pragma once

#include <cstddef>

#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/layout/cartesian_layout.hpp>

#include <sim/setup/run_settings.hpp>
#include <sim/setup/physics.hpp>
#include <sim/setup/lattice_instance_params.hpp>
#include <sim/cases/plane_poiseuille.hpp>
#include <sim/validation/convergence_test_traits_concepts.hpp>
#include <sim/validation/runners/run_monophase_convergence_test.hpp>
#include <sim/runners/run_forward_steady_state.hpp>
#include <sim/runners/run_convergence_tests_main.hpp>
#include <sim/app/detail/conv_test_constants.hpp>
#include <sim/app/detail/forward_run_constants.hpp>
#include <sim/app/detail/run_convergence_tests_generic.hpp>
#include <sim/app/detail/run_kind.hpp>


namespace sim::app {

    struct PlanePoiseuilleConvergenceTest{
        template <lbm::velocity::VelocitySet VS, validation::ConvergenceTestTraits Traits>
        auto run(
            setup::Physics<VS::D>         physics     = detail::conv_test_physics<VS::D>,
            setup::SteadyStateRunSettings settings    = detail::conv_test_rates_settings,
            lbm::Iteration                max_it_base = detail::conv_test_max_it_base
        ) {  
            using L = lbm::grid::CartesianLayout<VS::D>;
            constexpr std::size_t WallAxisIdx = 1;
            return validation::runMonophaseConvergenceTest<VS, Traits>(
                physics, settings, max_it_base,
                cases::PlanePoiseuilleRefinementStepFactory<VS, L, WallAxisIdx, Traits>{}
            );
        }
    };


    template <lbm::velocity::VelocitySet VS>
    auto runPlanePoiseuilleTests() {
        return detail::runDefaultConvergenceTestsGeneric<VS, PlanePoiseuilleConvergenceTest>();
    }


    template <lbm::velocity::VelocitySet VS>
    void runPlanePoiseuilleForward(
        setup::Physics<VS::D>         physics    = detail::forward_run_physics<VS::D>,
        setup::SteadyStateRunSettings settings   = detail::forward_steady_state_run_settings,
        setup::LatticeRunParams       run_params = detail::forwardRunParams<VS::D, detail::RunKind::SteadyState>()
    ) {
        using L = lbm::grid::CartesianLayout<VS::D>;
        constexpr std::size_t WallAxisIdx = 1;
        runners::runForwardSteadyState<VS>(
            physics, settings, run_params,
            cases::WithPlanePoiseuilleInstance<VS, L, WallAxisIdx>{},
            "plane_poiseuille"
        );
    }

} // namespace sim::app