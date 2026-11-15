// Plane-Poiseuille 3D Flow

#include <cstddef>

#include <lbm/velocity/sets/sets_3d.hpp>
#include <lbm/grid/layout/cartesian_layout.hpp>
#include <lbm/postprocess/errors/convergence_report.hpp>

#include <sim/physics.hpp>
#include <sim/steady_state_run_settings.hpp>
#include <sim/cases/plane_poiseuille.hpp>
#include <sim/validation/convergence_kind.hpp>
#include <sim/validation/refinements_descriptors.hpp>
#include <sim/validation/refinements_factory.hpp>
#include <sim/validation/refinement_policies_factory.hpp>
#include <sim/validation/sweep.hpp>


namespace sim::validation {

    template <>
    struct TestTraits<ConvergenceKind::GridRefinement> :
        public RefinementsRange<1, 5>, 
        public RefinementsTraits<lbm::Coord(2), lbm::Coord(2), lbm::Real(1e-2)>{};

} // namespace sim::validation


namespace {

    using VS = lbm::velocity::D3Q19;
    using L  = lbm::grid::CartesianLayout<VS::D>;
    using GridTestTraits = sim::validation::TestTraits<sim::validation::ConvergenceKind::GridRefinement>;
    
    constexpr std::size_t WallAxisIdx = 1;

    constexpr auto grid_refinements = sim::validation::makeRefinements<GridTestTraits::n_ref>(
        GridTestTraits::ref_base_value,
        GridTestTraits::ref_factor
    );

    constexpr sim::Physics<VS::D> physics{
        .Re    = lbm::Real(6.4),
        .rho_0 = lbm::Real(1),
        .u_0   = lbm::Field<VS::D>{}
    };
    constexpr sim::SteadyStateRunSettings settings{
        .tol = lbm::Real(1e-9),
        .check_every = lbm::Iteration(1e4),
        .log_every   = lbm::Iteration(1e8),
        .max_it_base = lbm::Iteration(1e4)
    };

} // namespace


int main() {

    const auto policies = sim::validation::makeRefinementPolicies<
        sim::validation::ConvergenceKind::GridRefinement,
        GridTestTraits,
        VS
    > (
        physics, settings
    );

    auto poiseuille_step = sim::cases::makePoiseuilleRefinementStep<VS, L, WallAxisIdx, GridTestTraits>(physics, settings, policies.nu, policies.max_it);

    const auto error_series = sim::validation::sweep(grid_refinements, poiseuille_step, policies.x_ref);
    lbm::postprocess::printConvergenceTable(error_series, "Grid Refinement test");

    return 0;
    
}