#pragma once

#include <utility>
#include <lbm/solver/run_policies_factories.hpp>
#include <sim/setup/lattice_instance_params.hpp>
#include <sim/setup/run_settings.hpp>

namespace sim::cases::detail {

    template <typename Dom, typename Solver, typename F>
    [[nodiscard]] auto finishUnsteadyRun(
        Dom& dom, Solver& solver, const setup::LatticeInstanceParams& params, F&& continuation
    ) noexcept {
        auto unsteady_run_policy = lbm::solver::makeFixedIterationRunPolicy(dom, params.max_it);
        return std::forward<F>(continuation)(solver, unsteady_run_policy);
    }

} // namespace sim::cases::detail