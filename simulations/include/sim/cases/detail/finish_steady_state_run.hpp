#pragma once

#include <lbm/solver/run_policies_factories.hpp>

#include <sim/lattice_instance_params.hpp>
#include <sim/steady_state_run_settings.hpp>

namespace sim::cases::detail {

    template <typename Dom, typename Solver, typename F>
    [[nodiscard]] auto finishSteadyStateRun(
        Dom& dom, Solver& solver,
        const LatticeInstanceParams& params, const SteadyStateRunSettings& settings,
        F&& continuation
    ) noexcept {
        auto steady_state_run_policy = lbm::solver::makeDefaultSteadyStateRunPolicy(dom, params.max_it, settings.tol, settings.check_every, settings.log_every);
        return std::forward<F>(continuation)(solver, steady_state_run_policy);
    }

} // namespace sim::cases::detail