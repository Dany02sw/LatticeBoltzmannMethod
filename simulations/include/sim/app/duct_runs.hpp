#pragma once

#include <cstddef>
#include <utility>
#include <source_location>

#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/layout/cartesian_layout.hpp>
#include <lbm/postprocess/errors/error_series.hpp>

#include <sim/physics.hpp>
#include <sim/steady_state_run_settings.hpp>
#include <sim/cases/duct.hpp>
#include <sim/validation/convergence_test_traits_concepts.hpp>
#include <sim/validation/run_monophase_convergence_test.hpp>
#include <sim/validation/convergence_kind.hpp>
#include <sim/validation/refinements_descriptors.hpp>
#include <sim/app/run_forward.hpp>


namespace sim::app {

    namespace detail {
    
        template <lbm::velocity::VelocitySet VS>
        [[nodiscard]] constexpr Physics<VS::D> ductPhysics() noexcept {
            return Physics<VS::D>{
                .Re    = lbm::Real(6.4),
                .rho_0 = lbm::Real(1),
                .u_0   = lbm::Field<VS::D>{}
            };
        }
    
    } // namespace detail

    template <lbm::velocity::VelocitySet VS, validation::ConvergenceTestTraits Traits>
    auto runDuctConvergenceTest() {  
        using L = lbm::grid::CartesianLayout<VS::D>;
        constexpr std::size_t FlowAxis = 0;
        constexpr std::size_t ForceDomainAxis = 1;
        constexpr std::size_t NTerms = 50;
        constexpr Physics<VS::D> physics = detail::ductPhysics<VS>();
        constexpr SteadyStateRunSettings settings{
            .tol = lbm::Real(1e-9),
            .check_every = lbm::Iteration(1e4),
            .log_every   = lbm::Iteration(1e4)
        };
        constexpr lbm::Iteration max_it_base = lbm::Iteration(1e6);
        return validation::runMonophaseConvergenceTest<VS, Traits>(
            physics, settings, max_it_base,
            cases::DuctRefinementStepFactory<VS, L, FlowAxis, ForceDomainAxis, NTerms, Traits>{}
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
    void runDuctForward(const std::source_location& src_loc = std::source_location::current()) {
        using L = lbm::grid::CartesianLayout<VS::D>;
        constexpr std::size_t FlowAxis = 0;
        constexpr std::size_t NTerms = 50;
        constexpr Physics<VS::D> physics = detail::ductPhysics<VS>();
        constexpr SteadyStateRunSettings settings{
            .tol = lbm::Real(1e-13),
            .check_every = lbm::Iteration(1e4),
            .log_every   = lbm::Iteration(1e4)
        };
        constexpr LatticeRunParams run_params{
            .n = lbm::Coord(64), .u = lbm::Real(1e-1), .max_it = lbm::Iteration(1e6)
        };
        const std::filesystem::path dir = std::filesystem::path(src_loc.file_name()).parent_path();
        const std::filesystem::path path = (dir.empty() ? std::filesystem::path(".") : dir) / "duct.vti";
        forwardSteadyState<VS>(
            physics, settings, run_params,
            cases::WithDuctInstance<VS, L, FlowAxis, NTerms>{},
            path.string()
        );
    } 


    template <lbm::velocity::VelocitySet VS>
    auto runDuctMain() {
        auto grid_errors = runDuctGridConvergenceTest<VS>();
        auto mach_errors = runDuctMachConvergenceTest<VS>();
        return std::pair{std::move(grid_errors), std::move(mach_errors)};
    }

} // namespace sim::app