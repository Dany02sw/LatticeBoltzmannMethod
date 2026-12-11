#pragma once

#include <utility>
#include <lbm/solver/run_policies_factories.hpp>
#include <sim/setup/lattice_instance_params.hpp>


namespace sim::cases::detail {

    template <typename Solver, typename F>
    [[nodiscard]] auto finishUnsteadyRun(
        Solver& solver, const setup::LatticeInstanceParams& params, F&& continuation
    ) noexcept {
        auto unsteady_run_policy = lbm::solver::makeFixedIterationRunPolicy(params.max_it);
        return std::forward<F>(continuation)(solver, unsteady_run_policy);
    }

    struct FinishUnsteadyRun {
        template <typename F>
        auto operator()(auto&, auto& solver, const setup::LatticeInstanceParams& p, F&& continuation) const noexcept {
            return finishUnsteadyRun(solver, p, std::forward<F>(continuation));
        }
    };

} // namespace sim::cases::detail