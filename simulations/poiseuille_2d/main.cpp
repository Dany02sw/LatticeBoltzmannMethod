#include <array>
#include <cstddef>
#include <string_view>
#include <chrono>
#include <utility>

#include <lbm/core.hpp>
#include <lbm/types.hpp>

#include <tbx/io/print.hpp>
#include <tbx/analysis/convergence_rates.hpp>

namespace {

    using VS = lbm::velocity::D2Q9;
    using L  = lbm::grid::CartesianLayout<VS::D>;

    struct Common {
        static constexpr lbm::Real           Re             = lbm::Real(6.4);
        static constexpr lbm::Real           rho_0          = lbm::Real(1);
        static constexpr lbm::Field<VS::D>   u_0            = lbm::Field<VS::D>{0, 0};

        static constexpr lbm::Coord          length_ratio   = lbm::Coord(1);
        static constexpr lbm::postprocess::NormKind NK      = lbm::postprocess::NormKind::L2;
        static constexpr lbm::Real           tol            = lbm::Real(1e-9);
        static constexpr lbm::Iteration      check_every    = lbm::Iteration(1e4);
        static constexpr lbm::Iteration      log_every      = lbm::Iteration(1e8);
        static constexpr lbm::Iteration      max_it_base    = lbm::Iteration(1e4);
        static constexpr auto                error_selector = &lbm::postprocess::Errors::l2;
    };

    enum class ConvergenceKind { GridRefinement, MachNumber };
    template <ConvergenceKind CK> struct TestTraits;

    template <>
    struct TestTraits<ConvergenceKind::GridRefinement> {
        static constexpr std::size_t n_min   = 1;
        static constexpr std::size_t n_max   = 5;
        static constexpr std::size_t n_ref   = n_max - n_min;
        static constexpr lbm::Coord  ny_base = 2;
        static constexpr lbm::Real   u_x_max = lbm::Real(1e-2);
    };

    template <>
    struct TestTraits<ConvergenceKind::MachNumber> {
        static constexpr lbm::Coord  ny_fixed            = 32;
        static constexpr lbm::Real   u_x_max_base        = lbm::Real(1e-2);
        static constexpr lbm::Real   u_refinement_factor = lbm::Real(0.5);
        static constexpr std::size_t n_min               = 3;
        static constexpr std::size_t n_max               = 6;
        static constexpr std::size_t n_ref               = n_max - n_min;
    };


    struct Results {
        lbm::postprocess::Errors errors;
        lbm::Real         h;
    };


    // FIX-ME: to be done with reductions ops
    template <std::size_t N, typename T>
    [[nodiscard]] constexpr T pow(const T base) {
        if constexpr (N == 0) {
            return T{1};
        } else {
            T result = base;
            for (std::size_t i = 1; i < N; ++i)
                result *= base;
            return result;
        }
    }

    template <std::size_t Nmax, std::size_t Nmin>
    [[nodiscard]] constexpr auto makeRefinements(const lbm::Real initial_value, const lbm::Real refinement_factor) noexcept {
        constexpr std::size_t N = Nmax - Nmin;
        static_assert(Nmax > 0 && Nmin > 0 && N > 0, "Invalid number of refinements!");
        const lbm::Coord first = pow<Nmin>(initial_value);
        std::array<lbm::Coord, N> result{first};
        for (std::size_t i = 1; i < N; ++i)
            result[i] = result[i-1] * refinement_factor;
        return result;
    }


    [[nodiscard]] constexpr auto makeGridRefinements() noexcept {
        using SpaceTraits = TestTraits<ConvergenceKind::GridRefinement>;
        return makeRefinements<SpaceTraits::n_max, SpaceTraits::n_min>(SpaceTraits::ny_base, SpaceTraits::ny_base);
    }


    template <std::size_t Nmax, std::size_t Nmin>
    [[nodiscard]] constexpr auto makeVelocityRefinements(const lbm::Real base) noexcept {
        using TimeTraits = TestTraits<ConvergenceKind::MachNumber>;
        constexpr std::size_t N = Nmax - Nmin;
        static_assert(Nmax > 0 && Nmin > 0 && N > 0, "Invalid number of refinements!");
        std::array<lbm::Real, N> result{};
        result[0] = base;
        for (std::size_t i = 0; i < Nmin; ++i)
            result[0] *= TimeTraits::u_refinement_factor;
        for (std::size_t i = 1; i < N; ++i)
            result[i] = result[i-1] * TimeTraits::u_refinement_factor;
        return result;
    }


    [[nodiscard]] auto makeBoundaryResolver(const lbm::grid::Grid<VS, L>& grid) {
        const lbm::Coords<VS::D>& sizes = grid.layout().sizes();

        const auto bounceback_owns = [=] (const lbm::Coords<VS::D>& raw_target) {
            return (raw_target[1] < 0) || (raw_target[1] > (sizes[1] - 1));
        };
        // const lbm::bcs::StaticEntry<VS, L, lbm::bcs::HalfwayBounceback<VS, L>, decltype(bounceback_owns)> bounceback_entry{bounceback_owns};
        auto bounceback_entry = lbm::bcs::makeStaticEntry<VS, L, lbm::bcs::HalfwayBounceback<VS, L>>(bounceback_owns);

        const auto periodic_owns = [=] (const lbm::Coords<VS::D>& raw_target) {
            return (raw_target[0] < 0) || (raw_target[0] >= sizes[0]);
        };
        // const lbm::bcs::StaticEntry<VS, L, lbm::bcs::Periodic<VS, L>, decltype(periodic_owns)> periodic_entry{periodic_owns};
        auto periodic_entry = lbm::bcs::makeStaticEntry<VS, L, lbm::bcs::Periodic<VS, L>>(periodic_owns);

        return lbm::bcs::StaticDomainBCs{std::move(bounceback_entry), std::move(periodic_entry)};
    }


    [[nodiscard]] auto makeConvergenceCriterion(const lbm::domain::Domain<VS, L>& dom) {
        using C  = lbm::convergence::VelocityConvergence<VS::D, Common::NK>;
        C velocity_convergence{dom.macroState(), Common::tol};
        return lbm::convergence::ConvergenceCriterionHandler{velocity_convergence, Common::check_every, Common::log_every};
    }


    [[nodiscard]] auto makeForcingTerm(const lbm::Field<VS::D>& f) {
        auto force_term = [=] (lbm::Index) noexcept { return f; };
        return lbm::forcing::makeGuoForcing<VS>(std::move(force_term));
    }


    [[nodiscard]] Results runTestCore(lbm::Coord ny, lbm::Real u_x_max, lbm::Real nu, lbm::Iteration max_it) {
        const lbm::Coord         nx    = Common::length_ratio * ny;
        const lbm::Coords<VS::D> sizes = {nx, ny};
      
        const lbm::Real omega  = lbm::utils::computeOmegaFromViscosity<VS>(nu);

        const     lbm::Real f_x = lbm::Real(8) * Common::rho_0 * nu * u_x_max / (ny * ny);
        constexpr lbm::Real f_y = lbm::Real(0);
        const     lbm::Field<VS::D> f{f_x, f_y};

        L layout{sizes};
        lbm::grid::Grid<VS, L> grid{layout};
        auto boundary_resolver = makeBoundaryResolver(grid);
        lbm::domain::Domain<VS, L> domain{std::move(grid), std::move(boundary_resolver)};
        auto convergence_criterion_handler = makeConvergenceCriterion(domain);
        lbm::equilibrium::BGK<VS> equilibrium_policy{};
        lbm::collision::SRT<VS> srt_collision{omega};
        auto forcing_scheme = makeForcingTerm(f);
        const auto ic = lbm::moments::makeConstantInitialMacroState<VS>(Common::rho_0, Common::u_0);
        lbm::solver::MonophaseSolver lbm_solver{
            domain,
            equilibrium_policy,
            srt_collision,
            forcing_scheme,
            ic
        };

        const auto start = std::chrono::steady_clock::now();
        lbm_solver.solve(convergence_criterion_handler, max_it);
        const auto end = std::chrono::steady_clock::now();
        const std::chrono::duration<lbm::Real> elapsed = end - start;
        tbx::io::print("Elapsed time:", elapsed.count(), " s\n");
        
        const auto lambda_u_ex  = [&] (const lbm::Coords<VS::D>& coords) -> lbm::Field<VS::D> {
            const     lbm::Coord y  = coords[1];
            const     lbm::Real u_x = (f_x / (lbm::Real(2) * Common::rho_0 * nu)) * (y + lbm::Real(0.5)) * (ny - lbm::Real(0.5) - y);
            constexpr lbm::Real u_y = lbm::Real(0);
            return {u_x, u_y};
        };
        lbm::GridBuffer<lbm::Field<VS::D>> u_ex_grid = lbm::grid::evalOnGrid<VS::D, lbm::Field<VS::D>>(grid.layout(), lambda_u_ex);
        
        const lbm::Real h      = lbm::Real(1) / ny;
        const lbm::Real weight = pow<VS::D>(h);
        auto errors = lbm::postprocess::gridErrors(lbm_solver.domain().macroState().velocityField(), u_ex_grid, weight);
        errors.printErrors();
        return { .errors = errors, .h = h };
    }

    template <std::size_t Nref>
    [[nodiscard]] auto postprocessResults(
        const std::array<Results, Nref>&   full_results,
        const std::array<lbm::Real, Nref>& refinements
    ) {
        std::array<lbm::Real, Nref> field_errors;
        std::ranges::transform(full_results, field_errors.begin(), [](const auto& e) { return e.errors.*Common::error_selector; });

        return tbx::analysis::convergenceRate(field_errors, refinements); 
    }


    [[nodiscard]] auto runSpaceTest() {
        using SpaceTraits = TestTraits<ConvergenceKind::GridRefinement>;
        const lbm::Real nu = lbm::utils::computeViscosityFromReynolds(SpaceTraits::u_x_max, SpaceTraits::ny_base, Common::Re);
        const std::array<lbm::Coord, SpaceTraits::n_ref> ny_vec = makeGridRefinements();
        std::array<Results, SpaceTraits::n_ref> results;
        for(std::size_t i = 0; i < SpaceTraits::n_ref; ++i) {
            const lbm::Iteration max_it = Common::max_it_base * (ny_vec[i] * ny_vec[i]) / (SpaceTraits::ny_base * SpaceTraits::ny_base);
            results[i]                  = runTestCore(ny_vec[i], SpaceTraits::u_x_max, nu, max_it);
        }

        std::array<lbm::Real, SpaceTraits::n_ref> h_ref;
        std::ranges::transform(results, h_ref.begin(), [] (const auto& r) { return r.h; });
        return postprocessResults<SpaceTraits::n_ref>(results, h_ref);
    }


    [[nodiscard]] auto runTimeTest() {
        using TimeTraits = TestTraits<ConvergenceKind::MachNumber>; 
        const std::array<lbm::Real, TimeTraits::n_ref> u_x_max_vec = makeVelocityRefinements<TimeTraits::n_max, TimeTraits::n_min>(TimeTraits::u_x_max_base);
        std::array<Results, TimeTraits::n_ref> results;
        for (std::size_t i = 0; i < TimeTraits::n_ref; ++i) {
            const lbm::Real      nu     = lbm::utils::computeViscosityFromReynolds(u_x_max_vec[i], TimeTraits::ny_fixed, Common::Re);
            const lbm::Iteration max_it = Common::max_it_base * (TimeTraits::u_x_max_base / u_x_max_vec[i]);
            results[i]                  = runTestCore(TimeTraits::ny_fixed, u_x_max_vec[i], nu, max_it);
        }

        const lbm::Real c_s = std::sqrt(VS::CS2);
 
        std::array<lbm::Real, TimeTraits::n_ref> ma_ref;
        std::ranges::transform(u_x_max_vec, ma_ref.begin(), [c_s] (const auto& u) { return u / c_s; });
        return postprocessResults<TimeTraits::n_ref>(results, ma_ref);  
    }

    

    void printRates(const auto& p, std::string_view header) {
        tbx::io::print("---", header, "---");
        std::ranges::for_each(p, [] (const auto& val) { tbx::io::print("rate:", val); });
    }

} // namespace


int main() {

    tbx::io::print("\nRun space convergence...");
    const auto space_p_l2 = runSpaceTest();

    tbx::io::print("\nRun time convergence...");
    const auto time_p_l2 = runTimeTest();

    printRates(space_p_l2, "Space convergence (h = 1/ny)");
    printRates(time_p_l2,  "Time/Mach convergence (nu, ny fixed)");
    
    return 0;
}