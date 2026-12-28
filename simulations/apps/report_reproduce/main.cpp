// Report Reproduce Main

#include <tbx/io/print.hpp>

#include <lbm/types.hpp>
#include <lbm/velocity/sets/sets_2d.hpp>
#include <lbm/velocity/sets/sets_3d.hpp>
#include <lbm/solver/factories/bgk_srt_monophase_solver_factory.hpp>
#include <lbm/solver/factories/bgk_trt_monophase_solver_factory.hpp>

#include <sim/app/couette_runs.hpp>
#include <sim/app/plane_poiseuille_runs.hpp>
#include <sim/app/hagen_poiseuille_runs.hpp>
#include <sim/app/obstructed_duct_runs.hpp>
#include <sim/app/detail/conv_test_traits.hpp>
#include <sim/validation/runners/run_monophase_convergence_test.hpp>
#include <sim/setup/physics.hpp>
#include <sim/setup/run_settings.hpp>
#include <sim/setup/lattice_instance_params.hpp>


int main () {

    tbx::io::print("################################################");
    tbx::io::print("### Statistical Mechanics Report - Reproduce ###");
    tbx::io::print("################################################\n");
    tbx::io::print(
        "WARNING: running the whole main can take a long time, it is meant to be a documentation script.\n"
    );


    // --------------------------------------------
    // --- Numerical Experiment 1: Couette Flow ---
    // --------------------------------------------
    tbx::io::print("--------------------------------------------");
    tbx::io::print("--- Numerical Experiment 1: Couette Flow ---");
    tbx::io::print("--------------------------------------------");
    using CouetteVS = lbm::velocity::D2Q9;
    using CouetteLayout = lbm::grid::CartesianLayout<CouetteVS::D>;
    constexpr std::size_t couette_wall_axis = 1;

    constexpr auto couette_conv_physics     = sim::setup::Physics<CouetteVS::D>{ .Re = lbm::Real(6.4) };
    constexpr auto couette_conv_settings    = sim::setup::SteadyStateRunSettings{
        .tol = lbm::Real(5e-13), .check_every = lbm::Iteration(1e4), .log_every = lbm::Iteration(1e4)
    };
    constexpr auto couette_conv_max_it_base = lbm::Iteration(1e6);

    constexpr auto couette_forward_physics  = sim::setup::Physics<CouetteVS::D>{ .Re = lbm::Real(10) };
    constexpr auto couette_forward_settings = sim::setup::SteadyStateRunSettings{
        .tol = lbm::Real(1e-13), .check_every = lbm::Iteration(1e4), .log_every = lbm::Iteration(1e4)
    };
    // D2Q9 -> D = 2
    constexpr auto couette_forward_params   = sim::setup::LatticeRunParams{
        .n = lbm::Coord(128), .u = lbm::Real(1e-1), .max_it = lbm::Iteration(1e6)
    };

    // always exact since it is a linear solution and LBM is a second
    // order method -> no slope
    tbx::io::print("Running Couette convergence study...");
    sim::app::CouetteConvergenceTest{}.run<
        CouetteVS, sim::app::detail::GridTestTraits<lbm::Coord(4)>, CouetteLayout, couette_wall_axis
    >(couette_conv_physics, couette_conv_settings, couette_conv_max_it_base);

    tbx::io::print("Running Couette forward...");
    sim::app::runCouetteForward<CouetteVS, CouetteLayout, couette_wall_axis>(
        couette_forward_physics, couette_forward_settings, couette_forward_params
    );


    // -----------------------------------------------------
    // --- Numerical Experiment 2: Plane Poiseuille Flow ---
    // -----------------------------------------------------
    tbx::io::print("-----------------------------------------------------");
    tbx::io::print("--- Numerical Experiment 2: Plane Poiseuille Flow ---");
    tbx::io::print("-----------------------------------------------------");
    using PlanePoiseuilleVS = lbm::velocity::D3Q19;
    using PlanePoiseuilleLayout = lbm::grid::CartesianLayout<PlanePoiseuilleVS::D>;
    constexpr std::size_t plane_poiseuille_wall_axis = 1;

    constexpr auto plane_poiseuille_conv_physics     = sim::setup::Physics<PlanePoiseuilleVS::D>{ .Re = lbm::Real(6.4) };
    constexpr auto plane_poiseuille_conv_srt_settings    = sim::setup::SteadyStateRunSettings{
        .tol = lbm::Real(1e-9), .check_every = lbm::Iteration(1e4), .log_every = lbm::Iteration(1e4)
    };
    constexpr auto plane_poiseuille_conv_trt_settings    = sim::setup::SteadyStateRunSettings{
        .tol = lbm::Real(5e-13), .check_every = lbm::Iteration(1e4), .log_every = lbm::Iteration(1e4)
    };
    constexpr auto plane_poiseuille_conv_max_it_base = lbm::Iteration(1e6);

    constexpr auto plane_poiseuille_forward_physics  = sim::setup::Physics<PlanePoiseuilleVS::D>{ .Re = lbm::Real(10) };
    constexpr auto plane_poiseuille_forward_settings = sim::setup::SteadyStateRunSettings{
        .tol = lbm::Real(1e-13), .check_every = lbm::Iteration(1e4), .log_every = lbm::Iteration(1e4)
    };
    // D3Q19 -> D = 3
    constexpr auto plane_poiseuille_forward_params   = sim::setup::LatticeRunParams{
        .n = lbm::Coord(64), .u = lbm::Real(1e-1), .max_it = lbm::Iteration(1e6)
    };

    // srt run -> slope 2
    tbx::io::print("Running Plane Poiseuille srt convergence study...");
    sim::app::PlanePoiseuilleConvergenceTest{}.run<
        PlanePoiseuilleVS, sim::app::detail::GridTestTraits<lbm::Coord(2)>, PlanePoiseuilleLayout, plane_poiseuille_wall_axis
    >(plane_poiseuille_conv_physics, plane_poiseuille_conv_srt_settings, plane_poiseuille_conv_max_it_base);

    // trt run with Magic Parameter = 3/16 -> exact, no slope
    tbx::io::print("Running Plane Poiseuille trt exact study...");
    sim::validation::runMonophaseConvergenceTest<
        PlanePoiseuilleVS, sim::app::detail::GridTestTraits<lbm::Coord(2)>
    >(
        plane_poiseuille_conv_physics, plane_poiseuille_conv_trt_settings, plane_poiseuille_conv_max_it_base,
        sim::cases::PlanePoiseuilleRefinementStepFactory<
            PlanePoiseuilleVS, PlanePoiseuilleLayout, plane_poiseuille_wall_axis,
            sim::app::detail::GridTestTraits<lbm::Coord(2)>,
            lbm::solver::BgkTrtMonophaseSolverFactory<PlanePoiseuilleVS, lbm::collision::MagicNumber::StraightWall>
        >{}
    );

    // forward run using srt
    tbx::io::print("Running Plane Poiseuille forward...");
    sim::app::runPlanePoiseuilleForward<PlanePoiseuilleVS, PlanePoiseuilleLayout, plane_poiseuille_wall_axis>(
        plane_poiseuille_forward_physics, plane_poiseuille_forward_settings, plane_poiseuille_forward_params
    );


    // -----------------------------------------------------
    // --- Numerical Experiment 3: Hagen Poiseuille Flow ---
    // -----------------------------------------------------
    tbx::io::print("-----------------------------------------------------");
    tbx::io::print("--- Numerical Experiment 3: Hagen Poiseuille Flow ---");
    tbx::io::print("-----------------------------------------------------");
    using HagenPoiseuilleVS = lbm::velocity::D3Q27;
    using HagenPoiseuilleLayout = lbm::grid::CartesianLayout<HagenPoiseuilleVS::D>;
    constexpr std::size_t hagen_poiseuille_flow_axis = 0;

    constexpr auto hagen_poiseuille_conv_physics     = sim::setup::Physics<HagenPoiseuilleVS::D>{ .Re = lbm::Real(6.4) };
    constexpr auto hagen_poiseuille_conv_settings    = sim::setup::SteadyStateRunSettings{
        .tol = lbm::Real(1e-9), .check_every = lbm::Iteration(1e4), .log_every = lbm::Iteration(1e4)
    };
    constexpr auto hagen_poiseuille_conv_max_it_base = lbm::Iteration(1e6);

    constexpr auto hagen_poiseuille_forward_physics  = sim::setup::Physics<HagenPoiseuilleVS::D>{ .Re = lbm::Real(10) };
    constexpr auto hagen_poiseuille_forward_settings = sim::setup::SteadyStateRunSettings{
        .tol = lbm::Real(1e-13), .check_every = lbm::Iteration(1e4), .log_every = lbm::Iteration(1e4)
    };
    // D3Q27 -> D = 3
    constexpr auto hagen_poiseuille_forward_params   = sim::setup::LatticeRunParams{
        .n = lbm::Coord(64), .u = lbm::Real(1e-1), .max_it = lbm::Iteration(1e6)
    };

    // staircase approximation -> slope 1
    tbx::io::print("Running Hagen Poiseuille convergence study...");
    sim::app::HagenPoiseuilleConvergenceTest{}.run<
        HagenPoiseuilleVS, sim::app::detail::GridTestTraits<lbm::Coord(4)>, HagenPoiseuilleLayout, hagen_poiseuille_flow_axis
    >(hagen_poiseuille_conv_physics, hagen_poiseuille_conv_settings, hagen_poiseuille_conv_max_it_base);

    tbx::io::print("Running Hagen Poiseuille forward...");
    sim::app::runHagenPoiseuilleForward<HagenPoiseuilleVS, HagenPoiseuilleLayout, hagen_poiseuille_flow_axis>(
        hagen_poiseuille_forward_physics, hagen_poiseuille_forward_settings, hagen_poiseuille_forward_params
    );


    // ----------------------------------------------------------------------
    // --- Numerical Experiment 4: Obstructed Duct Flow - Circle Obstacle ---
    // ----------------------------------------------------------------------
    tbx::io::print("----------------------------------------------------------------------");
    tbx::io::print("--- Numerical Experiment 4: Obstructed Duct Flow - Circle Obstacle ---");
    tbx::io::print("----------------------------------------------------------------------");
    using ObstructedDuctVS = lbm::velocity::D2Q9;
    using ObstructedDuctLayout = lbm::grid::CartesianLayout<ObstructedDuctVS::D>;
    constexpr std::size_t obstructed_duct_flow_axis = 0;

    constexpr auto obstructed_duct_physics    = sim::setup::Physics<ObstructedDuctVS::D>{ .Re = lbm::Real(10000) };
    constexpr auto obstructed_duct_save_every = lbm::Iteration(1e3);
    // D2Q9 -> D = 2; u = 1e-1 confirmed stable for this case (1e1 produces NaN).
    constexpr auto obstructed_duct_run_params = sim::setup::LatticeRunParams{
        .n = lbm::Coord(256), .u = lbm::Real(1e-1), .max_it = lbm::Iteration(1e6)
    };

    tbx::io::print("Running Obstructed Duct Circle forward...");
    sim::app::runObstructedDuctL2ForwardUnsteady<ObstructedDuctVS, ObstructedDuctLayout, obstructed_duct_flow_axis>(
        obstructed_duct_physics, obstructed_duct_save_every, obstructed_duct_run_params
    );

    return 0;
}