#pragma once

#include <utility>

#include <lbm/velocity/concepts.hpp>

#include <sim/setup/physics.hpp>
#include <sim/setup/lattice_instance_params.hpp>
#include <sim/cases/detail/finish_rest_ic_run.hpp>
#include <sim/cases/detail/finish_steady_state_run.hpp>


namespace sim::cases::detail {

    template <lbm::velocity::VelocitySet VS, typename SolverFactory, typename Force, typename F>
    auto finishRestIcSteadyStateRun(
        auto& dom, const setup::Physics<VS::D>& physics, const setup::LatticeInstanceParams& params,
        const auto& settings, Force&& forcing, F&& continuation
    ) {
        return finishRestIcRun<VS, SolverFactory>(
            dom, physics, params,
            std::forward<Force>(forcing), FinishSteadyStateRun{settings}, std::forward<F>(continuation)
        );
    }

} // namespace sim::cases::detail