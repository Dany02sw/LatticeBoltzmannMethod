#pragma once

#include <cstddef>
#include <utility>
#include <source_location>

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


namespace sim::app {

    namespace detail {
    
        template <lbm::velocity::VelocitySet VS>
        [[nodiscard]] constexpr setup::Physics<VS::D> planePoiseuillePhysics() noexcept {
            return setup::Physics<VS::D>{
                .Re    = lbm::Real(6.4),
                .rho_0 = lbm::Real(1)
            };
        }
    
    } // namespace detail

    template <lbm::velocity::VelocitySet VS, validation::ConvergenceTestTraits Traits>
    auto runPlanePoiseuilleConvergenceTest() {  
        using L = lbm::grid::CartesianLayout<VS::D>;
        constexpr std::size_t WallAxisIdx = 1;
        constexpr setup::Physics<VS::D> physics = detail::planePoiseuillePhysics<VS>();
        constexpr setup::SteadyStateRunSettings settings{
            .tol = lbm::Real(1e-9),
            .check_every = lbm::Iteration(1e4),
            .log_every   = lbm::Iteration(1e4)
        };
        constexpr lbm::Iteration max_it_base = lbm::Iteration(1e6);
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
    void runPlanePoiseuilleForward(const std::source_location& src_loc = std::source_location::current()) {
        using L = lbm::grid::CartesianLayout<VS::D>;
        constexpr std::size_t WallAxisIdx = 1;
        constexpr setup::Physics<VS::D> physics = detail::planePoiseuillePhysics<VS>();
        constexpr setup::SteadyStateRunSettings settings{
            .tol = lbm::Real(1e-13),
            .check_every = lbm::Iteration(1e4),
            .log_every   = lbm::Iteration(1e4)
        };
        constexpr lbm::Coord n_base = lbm::Coord(128);
        constexpr setup::LatticeRunParams run_params{
            .n = (VS::D == 2) ? n_base : n_base / 2, .u = lbm::Real(1e-1), .max_it = lbm::Iteration(1e6)
        };
        const std::filesystem::path dir = std::filesystem::path(src_loc.file_name()).parent_path();
        const std::filesystem::path path = (dir.empty() ? std::filesystem::path(".") : dir) / "plane_poiseuille.vti";
        runners::forwardSteadyState<VS>(
            physics, settings, run_params,
            cases::WithPlanePoiseuilleInstance<VS, L, WallAxisIdx>{},
            path.string()
        );
    } 


    template <lbm::velocity::VelocitySet VS>
    auto runPlanePoiseuilleMain() {
        auto grid_errors = runPlanePoiseuilleGridConvergenceTest<VS>();
        auto mach_errors = runPlanePoiseuilleMachConvergenceTest<VS>();
        return std::pair{std::move(grid_errors), std::move(mach_errors)};
    }

} // namespace sim::app