#pragma once

#include <cstddef>
#include <concepts>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>

#include <sim/setup/run_settings.hpp>
#include <sim/setup/physics.hpp>
#include <sim/setup/lattice_instance_params.hpp>
#include <sim/cases/obstructed_duct.hpp>
#include <sim/runners/run_forward_steady_state.hpp>
#include <sim/runners/run_forward_unsteady.hpp>
#include <sim/app/detail/run_convergence_tests_generic.hpp>
#include <sim/app/detail/default_template_parameters.hpp>
#include <sim/io/obstacle_name.hpp>


namespace sim::app {

    namespace detail {

        inline constexpr lbm::Iteration obstructed_duct_default_max_it = lbm::Iteration(1e6);

        inline constexpr setup::PlateauSteadyStateRunSettings obstructed_duct_plateau_settings{
            .plateau_tol = lbm::Real(1e-2),
            .lookback    = lbm::Iteration(5),
            .check_every = lbm::Iteration(1e4),
            .log_every   = lbm::Iteration(1e4)
        };

        inline constexpr lbm::Iteration obstructed_duct_unsteady_save_every = lbm::Iteration(1e3);

        // Local defaults: u = 1e-1 confirmed stable for this case (1e1 produces NaN).
        template <lbm::Dim D>
        [[nodiscard]] constexpr setup::LatticeRunParams obstructedDuctRunParams(
            lbm::Iteration max_it = obstructed_duct_default_max_it
        ) noexcept {
            constexpr lbm::Coord n = (D == 3) ? lbm::Coord(64) : lbm::Coord(256);
            return setup::LatticeRunParams{ .n = n, .u = lbm::Real(1e-1), .max_it = max_it };
        }

    } // namespace detail



    // Regimes picked for qualitative study only, not tied to a validated critical Re.
    template <lbm::Dim D> inline constexpr setup::Physics<D> obstructed_duct_low_re_physics{    .Re = lbm::Real(10)    };
    template <lbm::Dim D> inline constexpr setup::Physics<D> obstructed_duct_medium_re_physics{ .Re = lbm::Real(1000)  };
    template <lbm::Dim D> inline constexpr setup::Physics<D> obstructed_duct_high_re_physics{   .Re = lbm::Real(10000) };



    template <
        lbm::velocity::VelocitySet VS, lbm::postprocess::NormKind NK,
        lbm::grid::Layout<VS::D> L = detail::DefaultLayout<VS::D>, std::size_t FlowAxis = detail::default_flow_axis,
        typename RunSettings
    >
    void runObstructedDuctForward(
        setup::Physics<VS::D> physics, RunSettings run_settings, setup::LatticeRunParams run_params
    ) {
        const std::string tag = "obstructed_duct_" + io::obstacleName<VS::D>(NK);
        if constexpr (std::same_as<RunSettings, lbm::Iteration>) {
            runners::runForwardUnsteady<VS, L>(
                physics, run_settings, run_params, cases::WithObstructedDuctInstance<VS, L, FlowAxis, NK>{}, tag
            );
        } else {
            runners::runForwardSteadyState<VS>(
                physics, run_settings, run_params, cases::WithObstructedDuctInstance<VS, L, FlowAxis, NK>{}, tag
            );
        }
    }


    // --- Steady-state (+ plateau): covers low/medium Re. Pass physics explicitly to pick the regime. ---

    template <
        lbm::velocity::VelocitySet VS,
        lbm::grid::Layout<VS::D> L = detail::DefaultLayout<VS::D>, std::size_t FlowAxis = detail::default_flow_axis
    >
    void runObstructedDuctL1ForwardSteadyState(
        setup::Physics<VS::D>                physics    = obstructed_duct_medium_re_physics<VS::D>,
        setup::PlateauSteadyStateRunSettings settings   = detail::obstructed_duct_plateau_settings,
        setup::LatticeRunParams              run_params = detail::obstructedDuctRunParams<VS::D>()
    ) {
        return runObstructedDuctForward<VS, lbm::postprocess::NormKind::L1, L, FlowAxis>(physics, settings, run_params);
    } 

    template <
        lbm::velocity::VelocitySet VS,
        lbm::grid::Layout<VS::D> L = detail::DefaultLayout<VS::D>, std::size_t FlowAxis = detail::default_flow_axis
    >
    void runObstructedDuctL2ForwardSteadyState(
        setup::Physics<VS::D>                physics    = obstructed_duct_medium_re_physics<VS::D>,
        setup::PlateauSteadyStateRunSettings settings   = detail::obstructed_duct_plateau_settings,
        setup::LatticeRunParams              run_params = detail::obstructedDuctRunParams<VS::D>()
    ) {
        return runObstructedDuctForward<VS, lbm::postprocess::NormKind::L2, L, FlowAxis>(physics, settings, run_params);
    } 

    template <
        lbm::velocity::VelocitySet VS,
        lbm::grid::Layout<VS::D> L = detail::DefaultLayout<VS::D>, std::size_t FlowAxis = detail::default_flow_axis
    >
    void runObstructedDuctLInfForwardSteadyState(
        setup::Physics<VS::D>                physics    = obstructed_duct_medium_re_physics<VS::D>,
        setup::PlateauSteadyStateRunSettings settings   = detail::obstructed_duct_plateau_settings,
        setup::LatticeRunParams              run_params = detail::obstructedDuctRunParams<VS::D>()
    ) {
        return runObstructedDuctForward<VS, lbm::postprocess::NormKind::LInf, L, FlowAxis>(physics, settings, run_params);
    }


    // --- Unsteady: high Re, local save_every/run_params (not shared with TGV/acoustic wave defaults). ---

    template <
        lbm::velocity::VelocitySet VS,
        lbm::grid::Layout<VS::D> L = detail::DefaultLayout<VS::D>, std::size_t FlowAxis = detail::default_flow_axis
    >
    void runObstructedDuctL1ForwardUnsteady(
        setup::Physics<VS::D>   physics    = obstructed_duct_high_re_physics<VS::D>,
        lbm::Iteration          save_every = detail::obstructed_duct_unsteady_save_every,
        setup::LatticeRunParams run_params = detail::obstructedDuctRunParams<VS::D>()
    ) {
        return runObstructedDuctForward<VS, lbm::postprocess::NormKind::L1, L, FlowAxis>(physics, save_every, run_params);
    } 

    template <
        lbm::velocity::VelocitySet VS,
        lbm::grid::Layout<VS::D> L = detail::DefaultLayout<VS::D>, std::size_t FlowAxis = detail::default_flow_axis
    >
    void runObstructedDuctL2ForwardUnsteady(
        setup::Physics<VS::D>   physics    = obstructed_duct_high_re_physics<VS::D>,
        lbm::Iteration          save_every = detail::obstructed_duct_unsteady_save_every,
        setup::LatticeRunParams run_params = detail::obstructedDuctRunParams<VS::D>()
    ) {
        return runObstructedDuctForward<VS, lbm::postprocess::NormKind::L2, L, FlowAxis>(physics, save_every, run_params);
    } 

    template <
        lbm::velocity::VelocitySet VS,
        lbm::grid::Layout<VS::D> L = detail::DefaultLayout<VS::D>, std::size_t FlowAxis = detail::default_flow_axis
    >
    void runObstructedDuctLInfForwardUnsteady(
        setup::Physics<VS::D>   physics    = obstructed_duct_high_re_physics<VS::D>,
        lbm::Iteration          save_every = detail::obstructed_duct_unsteady_save_every,
        setup::LatticeRunParams run_params = detail::obstructedDuctRunParams<VS::D>()
    ) {
        return runObstructedDuctForward<VS, lbm::postprocess::NormKind::LInf, L, FlowAxis>(physics, save_every, run_params);
    } 

} // namespace sim::app