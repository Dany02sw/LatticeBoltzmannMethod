#pragma once

#include <cstddef>
#include <concepts>

#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/layout/cartesian_layout.hpp>

#include <sim/setup/run_settings.hpp>
#include <sim/setup/physics.hpp>
#include <sim/setup/lattice_instance_params.hpp>
#include <sim/cases/obstructed_duct.hpp>
#include <sim/runners/run_forward_steady_state.hpp>
#include <sim/runners/run_forward_unsteady.hpp>
#include <sim/app/detail/forward_run_constants.hpp>
#include <sim/app/detail/run_convergence_tests_generic.hpp>
#include <sim/app/detail/run_kind.hpp>
#include <sim/io/obstacle_name.hpp>


namespace sim::app {

    template <lbm::velocity::VelocitySet VS, lbm::postprocess::NormKind NK, typename RunSettings>
    void runObstructedDuctForward(
        setup::Physics<VS::D> physics, RunSettings run_settings, setup::LatticeRunParams run_params
    ) {
        using L = lbm::grid::CartesianLayout<VS::D>;
        constexpr std::size_t FlowAxis = 0;
        const std::string tag = "obstructed_duct_" + io::obstacleName<VS::D>(NK);
        if constexpr (std::same_as<RunSettings, setup::SteadyStateRunSettings>) {
            runners::runForwardSteadyState<VS>(
                physics, run_settings, run_params, cases::WithObstructedDuctInstance<VS, L, FlowAxis, NK>{}, tag
            );
        } else if constexpr (std::same_as<RunSettings, lbm::Iteration>) {
            runners::runForwardUnsteady<VS, L>(
                physics, run_settings, run_params, cases::WithObstructedDuctInstance<VS, L, FlowAxis, NK>{}, tag
            );
        } else {
            static_assert(VS::D == 0, "Invalid RunSettings type provided");
        }
    }



    template <lbm::velocity::VelocitySet VS>
    void runObstructedDuctL1ForwardSteadyState(
        setup::Physics<VS::D>         physics    = detail::forward_run_physics<VS::D>,
        setup::SteadyStateRunSettings settings   = detail::forward_steady_state_run_settings,
        setup::LatticeRunParams       run_params = detail::forwardRunParams<VS::D, detail::RunKind::SteadyState>()
    ) {
        return runObstructedDuctForward<VS, lbm::postprocess::NormKind::L1>(physics, settings, run_params);
    } 

    template <lbm::velocity::VelocitySet VS>
    void runObstructedDuctL2ForwardSteadyState(
        setup::Physics<VS::D>         physics    = detail::forward_run_physics<VS::D>,
        setup::SteadyStateRunSettings settings   = detail::forward_steady_state_run_settings,
        setup::LatticeRunParams       run_params = detail::forwardRunParams<VS::D, detail::RunKind::SteadyState>()
    ) {
        return runObstructedDuctForward<VS, lbm::postprocess::NormKind::L2>(physics, settings, run_params);
    } 

    template <lbm::velocity::VelocitySet VS>
    void runObstructedDuctLInfForwardSteadyState(
        setup::Physics<VS::D>         physics    = detail::forward_run_physics<VS::D>,
        setup::SteadyStateRunSettings settings   = detail::forward_steady_state_run_settings,
        setup::LatticeRunParams       run_params = detail::forwardRunParams<VS::D, detail::RunKind::SteadyState>()
    ) {
        return runObstructedDuctForward<VS, lbm::postprocess::NormKind::LInf>(physics, settings, run_params);
    }



    template <lbm::velocity::VelocitySet VS>
    void runObstructedDuctL1ForwardUnsteady(
        setup::Physics<VS::D>   physics    = detail::forward_run_physics<VS::D>,
        lbm::Iteration          save_every = detail::forward_unsteady_save_every,
        setup::LatticeRunParams run_params = detail::forwardRunParams<VS::D, detail::RunKind::Unsteady>()
    ) {
        return runObstructedDuctForward<VS, lbm::postprocess::NormKind::L1>(physics, save_every, run_params);
    } 

    template <lbm::velocity::VelocitySet VS>
    void runObstructedDuctL2ForwardUnsteady(
        setup::Physics<VS::D>   physics    = detail::forward_run_physics<VS::D>,
        lbm::Iteration          save_every = detail::forward_unsteady_save_every,
        setup::LatticeRunParams run_params = detail::forwardRunParams<VS::D, detail::RunKind::Unsteady>()
    ) {
        return runObstructedDuctForward<VS, lbm::postprocess::NormKind::L2>(physics, save_every, run_params);
    } 

    template <lbm::velocity::VelocitySet VS>
    void runObstructedDuctLInfForwardUnsteady(
        setup::Physics<VS::D>   physics    = detail::forward_run_physics<VS::D>,
        lbm::Iteration          save_every = detail::forward_unsteady_save_every,
        setup::LatticeRunParams run_params = detail::forwardRunParams<VS::D, detail::RunKind::Unsteady>()
    ) {
        return runObstructedDuctForward<VS, lbm::postprocess::NormKind::LInf>(physics, save_every, run_params);
    } 

} // namespace sim::app