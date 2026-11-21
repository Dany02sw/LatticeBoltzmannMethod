#pragma once

#include <cstddef>
#include <utility>

#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/layout/cartesian_layout.hpp>
#include <lbm/postprocess/errors/error_series.hpp>

#include <sim/physics.hpp>
#include <sim/steady_state_run_settings.hpp>
#include <sim/cases/couette.hpp>
#include <sim/validation/convergence_test_traits_concepts.hpp>
#include <sim/validation/run_monophase_convergence_test.hpp>
#include <sim/validation/convergence_kind.hpp>
#include <sim/validation/refinements_descriptors.hpp>


namespace sim::app {

    template <lbm::velocity::VelocitySet VS, validation::ConvergenceTestTraits Traits>
    auto runCouetteConvergenceTest() {  
        using L = lbm::grid::CartesianLayout<VS::D>;
        constexpr std::size_t WallAxisIdx = 1;
        constexpr Physics<VS::D> physics{
            .Re    = lbm::Real(6.4),
            .rho_0 = lbm::Real(1),
            .u_0   = lbm::Field<VS::D>{}
        };
        constexpr SteadyStateRunSettings settings{
            .tol = lbm::Real(1e-13),
            .check_every = lbm::Iteration(1e4),
            .log_every   = lbm::Iteration(1e4),
            .max_it_base = lbm::Iteration(1e6)
        };
        return validation::runMonophaseConvergenceTest<VS, Traits>(
            physics,
            settings,
            cases::CouetteRefinementStepFactory<VS, L, WallAxisIdx, Traits>{}
        );
    }

    
    template <lbm::velocity::VelocitySet VS>
    auto runCouetteGridConvergenceTest() {
        using GridTestTraits = sim::validation::TestTraits<
            sim::validation::ConvergenceKind::GridRefinement,
            sim::validation::RefinementsRange<1, 5>,
            sim::validation::RefinementsTraits<lbm::Coord(4), lbm::Coord(2), lbm::Real(1e-2)>
        >;
        return runCouetteConvergenceTest<VS, GridTestTraits>();
    }


    template <lbm::velocity::VelocitySet VS>
    auto runCouetteMachConvergenceTest() {
        using MachTestTraits = sim::validation::TestTraits<
            sim::validation::ConvergenceKind::MachNumber,
            sim::validation::RefinementsRange<3, 6>,
            sim::validation::RefinementsTraits<lbm::Real(1e-2), lbm::Real(0.5), lbm::Coord(32)>
        >;
        return runCouetteConvergenceTest<VS, MachTestTraits>();
    }


    template <lbm::velocity::VelocitySet VS>
    auto runCouetteMain() {
        auto grid_errors = runCouetteGridConvergenceTest<VS>();
        auto mach_errors = runCouetteMachConvergenceTest<VS>();
        return std::pair{std::move(grid_errors), std::move(mach_errors)};
    }

} // namespace sim::app