#pragma once

#include <cstddef>

#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/layout/cartesian_layout.hpp>

#include <sim/setup/run_settings.hpp>
#include <sim/setup/physics.hpp>
#include <sim/setup/lattice_instance_params.hpp>
#include <sim/cases/obstructed_duct.hpp>
#include <sim/runners/run_forward_steady_state.hpp>
#include <sim/app/detail/forward_run_constants.hpp>
#include <sim/app/detail/run_convergence_tests_generic.hpp>
#include <sim/app/detail/run_kind.hpp>
#include <sim/io/obstacle_name.hpp>


namespace sim::app {

    template <lbm::velocity::VelocitySet VS, lbm::postprocess::NormKind NK>
    void runObstructedDuctForward(
        setup::Physics<VS::D>         physics,
        setup::SteadyStateRunSettings settings,
        setup::LatticeRunParams       run_params
    ) {
        using L = lbm::grid::CartesianLayout<VS::D>;
        constexpr std::size_t FlowAxis = 0;
        runners::runForwardSteadyState<VS>(
            physics, settings, run_params,
            cases::WithObstructedDuctInstance<VS, L, FlowAxis, NK>{},
            "obstructed_duct_" + io::obstacleName<VS::D>(NK)
        );
    } 

    template <lbm::velocity::VelocitySet VS>
    void runObstructedDuctL1Forward(
        setup::Physics<VS::D>         physics    = detail::forward_run_physics<VS::D>,
        setup::SteadyStateRunSettings settings   = detail::forward_steady_state_run_settings,
        setup::LatticeRunParams       run_params = detail::forwardRunParams<VS::D, detail::RunKind::SteadyState>()
    ) {
        return runObstructedDuctForward<VS, lbm::postprocess::NormKind::L1>(physics, settings, run_params);
    } 

    template <lbm::velocity::VelocitySet VS>
    void runObstructedDuctL2Forward(
        setup::Physics<VS::D>         physics    = detail::forward_run_physics<VS::D>,
        setup::SteadyStateRunSettings settings   = detail::forward_steady_state_run_settings,
        setup::LatticeRunParams       run_params = detail::forwardRunParams<VS::D, detail::RunKind::SteadyState>()
    ) {
        return runObstructedDuctForward<VS, lbm::postprocess::NormKind::L2>(physics, settings, run_params);
    } 

    template <lbm::velocity::VelocitySet VS>
    void runObstructedDuctLInfForward(
        setup::Physics<VS::D>         physics    = detail::forward_run_physics<VS::D>,
        setup::SteadyStateRunSettings settings   = detail::forward_steady_state_run_settings,
        setup::LatticeRunParams       run_params = detail::forwardRunParams<VS::D, detail::RunKind::SteadyState>()
    ) {
        return runObstructedDuctForward<VS, lbm::postprocess::NormKind::LInf>(physics, settings, run_params);
    } 

} // namespace sim::app