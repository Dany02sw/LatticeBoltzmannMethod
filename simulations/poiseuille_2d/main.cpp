#include <lbm/core.hpp>
#include <lbm/types.hpp>

namespace {

    using VS = lbm::velocity::D2Q9;
    using L  = lbm::grid::CartesianLayout<VS::D>;
    

    [[nodiscard]] auto makeDomainBCs(lbm::grid::Grid<VS, L>& grid) {
        const lbm::Coords<VS::D>& sizes = grid.layout().sizes(); 
        const auto bounceback_mask = [&] (const lbm::Coords<VS::D>& coords) {
            return (coords[1] == 0) || (coords[1] == (sizes[1] - 1));
        };
        lbm::bcs::BCManager<VS, L, lbm::bcs::BouncebackBC<VS, L>> bounceback{
            grid,
            bounceback_mask
        };

        const auto periodic_mask = [&] (const lbm::Coords<VS::D>& coords) {
            return !bounceback_mask(coords) && ((coords[0] == 0) || (coords[0] == (sizes[0] - 1)));
        };
        lbm::bcs::BCManager<VS, L, lbm::bcs::PeriodicBC<VS, L>> periodic{
            grid,
            periodic_mask
        };

        return lbm::bcs::DomainBCs{bounceback, periodic};
    }


    [[nodiscard]] auto makeConvergenceCriterion(
        const lbm::grid::Grid<VS, L>& grid,
        lbm::Real tol,
        lbm::IterIndex check_every
    ) {
        using C  = lbm::convergence::VelocityConvergence<VS::D, lbm::grid::NormKind::L2>;
        C velocity_convergence{grid.macroState(), tol};
        return lbm::convergence::ConvergenceCriterionHandler{velocity_convergence, check_every};
    }


    [[nodiscard]] auto makeForcingTerm(const lbm::Real omega) {
        constexpr lbm::Real f_x = lbm::Real(1);
        constexpr lbm::Real f_y = lbm::Real(0);
        const auto force_term = [=] (lbm::Index idx) { return lbm::Field<VS::D>{f_x, f_y}; };
        return lbm::force::GuoForcing<VS, decltype(force_term)>{force_term, omega};
    }

} // namespace


int main() {

    constexpr lbm::Coord nx = 10;
    constexpr lbm::Coord ny = 100;
    constexpr lbm::Coords<VS::D> sizes = {nx, ny};

    L layout{sizes};
    lbm::grid::Grid<VS, L> grid{layout};

    lbm::bcs::DomainBCs domain_bcs = makeDomainBCs(grid);

    constexpr lbm::Real      tol         = lbm::Real(1e-10);
    constexpr lbm::IterIndex check_every = lbm::IterIndex(10);
    auto convergence_criterion_handler   = makeConvergenceCriterion(grid, tol, check_every);

    constexpr lbm::Real omega = lbm::Real(1); // fix-me
    lbm::equilibrium::BGKPolicy<VS> equilibrium_policy{};
    lbm::collision::BGKOperator<VS> bgk_collision{omega};

    auto forcing_scheme = makeForcingTerm(omega);
    
    constexpr lbm::Real rho_0 = lbm::Real(1);
    constexpr lbm::Field<VS::D> u_0{};
    lbm::solver::LBMSolver lbm_solver{
        grid,
        equilibrium_policy,
        bgk_collision,
        forcing_scheme,
        domain_bcs,
        convergence_criterion_handler,
        rho_0,
        u_0
    };

    constexpr lbm::IterIndex max_it = 10000;
    lbm_solver.solve(max_it);
    
    return 0;
}