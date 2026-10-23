#include <array>
#include <cstddef>
#include <string_view>

#include <lbm/core.hpp>
#include <lbm/types.hpp>

#include <tbx/io/print.hpp>
#include <tbx/analysis/convergence_rates.hpp>

namespace {

    using VS = lbm::velocity::D2Q9;
    using L  = lbm::grid::CartesianLayout<VS::D>;

    constexpr lbm::Coord length_ratio = 1;

    template <std::size_t N, typename T>
    [[nodiscard]] constexpr T pow(const T base) {
        T result = base;
        for (std::size_t i = 1; i < N; ++i)
            result *= base;
        return result;
    }

    template <std::size_t Nmax, std::size_t Nmin>
    [[nodiscard]] constexpr auto makeGridRefinements(const lbm::Real base) noexcept {
        constexpr std::size_t N = Nmax - Nmin;
        static_assert(Nmax > 0 && Nmin > 0 && N > 0, "Invalid number of refinements!");
        const lbm::Coord first = pow<Nmin>(base);
        std::array<lbm::Coord, N> result{first};
        for (std::size_t i = 1; i < N; ++i)
            result[i] = result[i-1] * base;
        return result;
    }


    template <std::size_t Nmax, std::size_t Nmin>
    [[nodiscard]] constexpr auto makeVelocityRefinements(const lbm::Real base) noexcept {
        constexpr std::size_t N = Nmax - Nmin;
        static_assert(Nmax > 0 && Nmin > 0 && N > 0, "Invalid number of refinements!");
        std::array<lbm::Real, N> result{};
        result[0] = base;
        for (std::size_t i = 0; i < Nmin; ++i)
            result[0] *= lbm::Real(0.5);
        for (std::size_t i = 1; i < N; ++i)
            result[i] = result[i-1] * lbm::Real(0.5);
        return result;
    }
    

    [[nodiscard]] auto makeDomainBCs(lbm::grid::Grid<VS, L>& grid) {
        const lbm::Coords<VS::D>& sizes = grid.layout().sizes(); 
        const auto bounceback_mask = [=] (const lbm::Coords<VS::D>& coords) {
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


    [[nodiscard]] lbm::grid::Errors runTestCore(lbm::Coord ny, lbm::Real u_x_max, lbm::Real nu, lbm::IterIndex max_it = 10000) {
        const lbm::Coord nx = length_ratio * ny;
        const lbm::Coords<VS::D> sizes = {nx, ny};

        
        const lbm::Real omega  = lbm::utils::computeOmegaFromViscosity<VS>(nu);

        constexpr lbm::Real         rho_0 = lbm::Real(1);
        constexpr lbm::Field<VS::D> u_0   = lbm::Field<VS::D>{0, 0};

        const     lbm::Real f_x = lbm::Real(8) * rho_0 * nu * u_x_max / (ny * ny);
        constexpr lbm::Real f_y = lbm::Real(0);
        const     lbm::Field<VS::D> f{f_x, f_y};

        constexpr lbm::grid::NormKind NK     = lbm::grid::NormKind::L2;

        constexpr lbm::Real      tol         = lbm::Real(1e-6);
        constexpr lbm::IterIndex check_every = lbm::IterIndex(1000);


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
        
        tbx::io::print(nx, ny);
        auto errors = lbm::grid::gridErrors(grid.macroState().velocityField(), u_ex_grid);
        auto idx = 4;
        auto idx_to_coords = grid.layout().idxToCoords(idx);
        tbx::io::print("coords:", idx_to_coords[0], idx_to_coords[1]);
        tbx::io::print("u:", grid.macroState().velocityField()[idx][0], grid.macroState().velocityField()[idx][1]);
        tbx::io::print("rho:", grid.macroState().densityField()[idx]);
        tbx::io::print("f_new:", grid.populations().f_new(idx, 1));
        tbx::io::print("u_ex:", u_ex_grid[idx][0], u_ex_grid[idx][1]);
        errors.printErrors();
        return errors;
    }

    template <std::size_t Nmax, std::size_t Nmin>
    [[nodiscard]] auto runSpaceTest(const lbm::Coord ny_base, const lbm::Real u_x_max) {
        constexpr lbm::Real Re      = 1;
        const lbm::Real nu          = lbm::utils::computeViscosityFromReynolds(u_x_max, ny_base, Re);
        constexpr std::size_t n_ref = Nmax - Nmin; 
        const std::array<lbm::Coord, n_ref> ny_vec = makeGridRefinements<Nmax, Nmin>(ny_base);
        std::array<lbm::grid::Errors, n_ref> errors;
        for(std::size_t i = 0; i < n_ref; ++i) {
            const lbm::IterIndex max_it = 10000 * (ny_vec[i] * ny_vec[i]) / (ny_base * ny_base);
            errors[i]          = runTestCore(ny_vec[i], u_x_max, nu, max_it);
        }

        std::array<lbm::Real, n_ref> l2_errors;
        std::ranges::transform(errors, l2_errors.begin(), [](const auto& e) { return e.l2; });

        std::array<lbm::Real, n_ref> h;
        std::ranges::transform(ny_vec, h.begin(), [] (const auto& ny) { return lbm::Real(1) / ny; });
        return tbx::analysis::convergenceRate(l2_errors, h);
    }


    template <std::size_t Nmax, std::size_t Nmin>
    [[nodiscard]] auto runTimeTest(const lbm::Coord ny, const lbm::Real u_x_max_base) {
        constexpr lbm::Real Re      = 6.4;
        constexpr std::size_t n_ref = Nmax - Nmin;
 
        
 
        const std::array<lbm::Real, n_ref> u_x_max_vec = makeVelocityRefinements<Nmax, Nmin>(u_x_max_base);
 
        std::array<lbm::grid::Errors, n_ref> errors;
        for (std::size_t i = 0; i < n_ref; ++i) {
            const lbm::Real nu = lbm::utils::computeViscosityFromReynolds(u_x_max_vec[i], ny, Re);
            errors[i] = runTestCore(ny, u_x_max_vec[i], nu);
        }
 
        std::array<lbm::Real, n_ref> l2_errors;
        std::ranges::transform(errors, l2_errors.begin(), [](const auto& e) { return e.l2; });

        const lbm::Real c_s = std::sqrt(VS::CS2);
 
        std::array<lbm::Real, n_ref> ma;
        std::ranges::transform(u_x_max_vec, ma.begin(), [c_s] (const auto& u) { return u / c_s; });
 
        return tbx::analysis::convergenceRate(l2_errors, ma);  
    }

    void printRates(const auto& p, std::string_view header) {
        tbx::io::print("---", header, "---");
        std::ranges::for_each(p, [] (const auto& val) { tbx::io::print("rate:", val); });
    }

} // namespace


int main() {

    constexpr std::size_t n_min   = 2;
    constexpr std::size_t n_max   = 8;
    constexpr lbm::Coord  ny_base = 2;
    constexpr lbm::Real   u_x_max = lbm::Real(1e-2);

    tbx::io::print("\nRun space convergence...");
    const auto space_p_l2 = runSpaceTest<n_max, n_min>(ny_base, u_x_max);

    constexpr lbm::Coord ny_fixed    = 64;
    constexpr lbm::Real u_x_max_base = lbm::Real(1e-2);

    tbx::io::print("\nRun time convergence...");
    const auto time_p_l2 = runTimeTest<n_max, n_min>(ny_fixed, u_x_max_base);

    printRates(space_p_l2, "Space convergence (h = 1/ny)");
    printRates(time_p_l2, "Time/Mach convergence (nu, ny fixed)");
    
    return 0;
}