#include <lbm/core.hpp>
#include <lbm/types.hpp>
#include <lbm/utils.hpp>
#include <tbx/io/print.hpp>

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


    template <lbm::grid::NormKind NK>
    [[nodiscard]] auto makeConvergenceCriterion(
        const lbm::grid::Grid<VS, L>& grid,
        lbm::Real tol,
        lbm::IterIndex check_every
    ) {
        using C  = lbm::convergence::VelocityConvergence<VS::D, NK>;
        C velocity_convergence{grid.macroState(), tol};
        return lbm::convergence::ConvergenceCriterionHandler{velocity_convergence, check_every};
    }


    [[nodiscard]] auto makeForcingTerm(const lbm::Real omega, const lbm::Field<VS::D>& f) {
        const auto force_term = [=] (lbm::Index) { return f; };
        return lbm::force::GuoForcing<VS, decltype(force_term)>{force_term, omega};
    }


} // namespace


int main() {

    constexpr lbm::Coord nx = 200;
    constexpr lbm::Coord ny = 20;
    constexpr lbm::Coords<VS::D> sizes = {nx, ny};

    L layout{sizes};
    lbm::grid::Grid<VS, L> grid{layout};

    lbm::bcs::DomainBCs domain_bcs = makeDomainBCs(grid);

    constexpr lbm::grid::NormKind NK     = lbm::grid::NormKind::L2;
    constexpr lbm::Real      tol         = lbm::Real(5e-5);
    constexpr lbm::IterIndex check_every = lbm::IterIndex(1000);
    auto convergence_criterion_handler   = makeConvergenceCriterion<NK>(grid, tol, check_every);

    constexpr lbm::Real omega = lbm::Real(1); // fix-me
    lbm::equilibrium::BGKPolicy<VS> equilibrium_policy{};
    lbm::collision::BGKOperator<VS> bgk_collision{omega};

    constexpr lbm::Field<VS::D> f{lbm::Real(1e-5), lbm::Real(0)};
    auto forcing_scheme = makeForcingTerm(omega, f);
    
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

    constexpr lbm::IterIndex max_it = 100000;
    lbm_solver.solve(max_it);
    
    constexpr lbm::Real tau = lbm::Real(1) / omega; 
    constexpr lbm::Real nu  = VS::CS2 * (tau - lbm::Real(0.5));
    const auto lambda_u_ex  = [&] (const lbm::Coords<VS::D>& coords) -> lbm::Field<VS::D> {
        const lbm::Coord y  = coords[1];
        const lbm::Real u_x = (f[0] / (lbm::Real(2) * rho_0 * nu)) * y * (sizes[1] - y);
        constexpr lbm::Real u_y = lbm::Real(0);
        return {u_x, u_y};
    };
    lbm::GridBuffer<lbm::Field<VS::D>> u_ex_grid;
    u_ex_grid.resize(grid.layout().gridVolume());
    for (lbm::Index idx = 0; idx < grid.layout().gridVolume(); ++idx) {
        const lbm::Coords<VS::D> current_coords = grid.layout().idxToCoords(idx);
        u_ex_grid.emplace_back(lambda_u_ex(current_coords));
    }

    const lbm::Real error_L2 = lbm::grid::gridError<NK>(grid.macroState().velocityField(), u_ex_grid);
    tbx::io::print("||u - u_ex||_L2 =", error_L2);
    const lbm::Real error_LInf = lbm::grid::gridError<lbm::grid::NormKind::LInf>(grid.macroState().velocityField(), u_ex_grid);
    tbx::io::print("||u - u_ex||_LInf =", error_LInf);

    return 0;
}