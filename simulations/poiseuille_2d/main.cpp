#include <array>
#include <cstddef>
#include <lbm/core.hpp>
#include <lbm/types.hpp>

#include <tbx/io/print.hpp>
#include <tbx/analysis/convergence_rates.hpp>

namespace {

    using VS = lbm::velocity::D2Q9;
    using L  = lbm::grid::CartesianLayout<VS::D>;

    constexpr lbm::Coord length_ratio = 10;

    template <std::size_t N>
    [[nodiscard]] constexpr std::array<lbm::Coord, N> makeGridRefinements() noexcept {
        static_assert(N > 0, "Invalid number of refinements!");
        constexpr lbm::Coord ny_base = 4;
        std::array<lbm::Coord, N> result{ny_base};
        for (std::size_t i = 1; i < N; ++i)
            result[i] = result[i-1] * ny_base;
        return result;
    }
    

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


    [[nodiscard]] lbm::grid::Errors runTest(lbm::Coord ny) {
        const lbm::Coord nx = length_ratio * ny;
        const lbm::Coords<VS::D> sizes = {nx, ny};

        constexpr lbm::Real Re      = 1;
        constexpr lbm::Real u_x_max = lbm::Real(1e-2);

        const lbm::Real nu    = u_x_max * ny / Re;
        const lbm::Real omega = lbm::utils::computeOmegaFromViscosity<VS>(nu);

        constexpr lbm::Real         rho_0 = lbm::Real(1);
        constexpr lbm::Field<VS::D> u_0   = lbm::Field<VS::D>{0, 0};

        const     lbm::Real f_x = lbm::Real(8) * rho_0 * nu * u_x_max / (ny * ny);
        constexpr lbm::Real f_y = lbm::Real(0);
        const     lbm::Field<VS::D> f{f_x, f_y};

        constexpr lbm::grid::NormKind NK     = lbm::grid::NormKind::L2;

        constexpr lbm::Real      tol         = lbm::Real(5e-5);
        constexpr lbm::IterIndex check_every = lbm::IterIndex(1000);
        constexpr lbm::IterIndex max_it      = lbm::IterIndex(20001);


        L layout{sizes};
        lbm::grid::Grid<VS, L> grid{layout};
        lbm::bcs::DomainBCs domain_bcs = makeDomainBCs(grid);
        auto convergence_criterion_handler = makeConvergenceCriterion<NK>(grid, tol, check_every);
        lbm::equilibrium::BGKPolicy<VS> equilibrium_policy{};
        lbm::collision::BGKOperator<VS> bgk_collision{omega};
        auto forcing_scheme = makeForcingTerm(omega, f);
        const auto ic = lbm::moments::makeConstantInitialMacroState<VS>(rho_0, u_0);
        lbm::solver::LBMSolver lbm_solver{
            grid,
            equilibrium_policy,
            bgk_collision,
            forcing_scheme,
            domain_bcs,
            convergence_criterion_handler,
            ic
        };

        
        lbm_solver.solve(max_it);
        
        const auto lambda_u_ex  = [&] (const lbm::Coords<VS::D>& coords) -> lbm::Field<VS::D> {
            const lbm::Coord y  = coords[1];
            const lbm::Real u_x = (f_x / (lbm::Real(2) * rho_0 * nu)) * y * (ny - y);
            constexpr lbm::Real u_y = lbm::Real(0);
            return {u_x, u_y};
        };
        lbm::GridBuffer<lbm::Field<VS::D>> u_ex_grid = lbm::grid::evalOnGrid<VS::D, lbm::Field<VS::D>>(grid.layout(), lambda_u_ex);
        
        return lbm::grid::gridErrors(grid.macroState().velocityField(), u_ex_grid);
    }

} // namespace


int main() {

    constexpr std::size_t n_ref = 3;
    constexpr std::array<lbm::Coord, n_ref> ny_vec = makeGridRefinements<n_ref>();
    std::array<lbm::grid::Errors, n_ref> errors;
    for(std::size_t i = 0; i < n_ref; ++i)
        errors[i] = runTest(ny_vec[i]);
    
    std::array<lbm::Real, n_ref> l2_errors;
    std::ranges::transform(errors, l2_errors.begin(), [](const auto& e) { return e.l2; });
    const tbx::analysis::RateBufferType<lbm::Real, n_ref> p_l2 = tbx::analysis::convergenceRate(
        l2_errors,
        lbm::Real(ny_vec[0])
    );
    std::ranges::for_each(
        p_l2,
        [] (const auto& val) {
            tbx::io::print("rate:", val);
        }
    );
    
    return 0;
}