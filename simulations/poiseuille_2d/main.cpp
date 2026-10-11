#include <lbm/core.hpp>

int main(){

    using namespace lbm;

    using VS = velocity::D2Q9;

    int nx = 400;
    int ny = 100;
    auto grid_obj = grid::makeGrid<grid::Kind::CARTESIAN, VS>(nx, ny);
    
    using R = bcs::PeriodicBC<VS>;
    using T = bcs::BouncebackBC<VS>;
    using L = bcs::PeriodicBC<VS>;
    using B = bcs::BouncebackBC<VS>;
    auto domain_bc = bcs::makeDomainBCs<VS::D, R, T, L, B>();

    auto eq_op   = equilibrium::BGKEquilibrium<VS>{};
    double omega = 1.0;
    auto co_op   = collision::BGKOperator<VS>{omega};
    auto coll_model = collision::makeCollisionModel<VS>(eq_op, co_op);

    auto lbm_solver = solver::makeSolver<VS>(grid_obj, coll_model, domain_bc);

    int timesteps = 100;
    lbm_solver.solve(timesteps);

    return 0;
}