// Plane-Poiseuille 3D Flow

#include <lbm/velocity/sets/sets_3d.hpp>

#include <sim/validation/convergence_kind.hpp>
#include <sim/validation/refinements_descriptors.hpp>
#include <sim/app/plane_poiseuille_convergence_test.hpp>


int main () {
    using VS = lbm::velocity::D3Q19;

    using GridTestTraits = sim::validation::TestTraits<
        sim::validation::ConvergenceKind::GridRefinement,
        sim::validation::RefinementsRange<1, 5>,
        sim::validation::RefinementsTraits<lbm::Coord(2), lbm::Coord(2), lbm::Real(1e-2)>
    >;

    using MachTestTraits = sim::validation::TestTraits<
        sim::validation::ConvergenceKind::MachNumber,
        sim::validation::RefinementsRange<3, 6>,
        sim::validation::RefinementsTraits<lbm::Real(1e-2), lbm::Real(0.5), lbm::Coord(32)>
    >;

    sim::app::runPlanePoiseuilleConvergenceTest<VS, GridTestTraits>();
    sim::app::runPlanePoiseuilleConvergenceTest<VS, MachTestTraits>();

    return 0;
}
