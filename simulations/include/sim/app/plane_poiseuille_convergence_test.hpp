#pragma once

#include <cstddef>

#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/layout/cartesian_layout.hpp>
#include <lbm/postprocess/errors/error_series.hpp>

#include <sim/physics.hpp>
#include <sim/steady_state_run_settings.hpp>
#include <sim/cases/plane_poiseuille.hpp>
#include <sim/validation/convergence_test_traits_concepts.hpp>
#include <sim/validation/run_monophase_convergence_test.hpp>


namespace sim::app {

    template <lbm::velocity::VelocitySet VS, validation::ConvergenceTestTraits Traits>
    auto runPlanePoiseuilleConvergenceTest() {  
        using L = lbm::grid::CartesianLayout<VS::D>;
        constexpr std::size_t WallAxisIdx = 1;
        constexpr Physics<VS::D> physics{
            .Re    = lbm::Real(6.4),
            .rho_0 = lbm::Real(1),
            .u_0   = lbm::Field<VS::D>{}
        };
        constexpr SteadyStateRunSettings settings{
            .tol = lbm::Real(1e-9),
            .check_every = lbm::Iteration(1e4),
            .log_every   = lbm::Iteration(1e4),
            .max_it_base = lbm::Iteration(1e4)
        };
        return validation::runMonophaseConvergenceTest<VS, Traits>(
            physics,
            settings,
            cases::PoiseuilleRefinementStepFactory<VS, L, WallAxisIdx, Traits>{}
        );
    }

} // namespace sim::app