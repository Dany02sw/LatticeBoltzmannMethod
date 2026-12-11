#pragma once

#include <utility>
#include <lbm/solver/run_policies_factories.hpp>
#include <sim/setup/lattice_instance_params.hpp>
#include <sim/setup/run_settings.hpp>

namespace sim::cases::detail {

    template <typename Dom, typename Solver, typename F>
    [[nodiscard]] auto finishSteadyStateRun(
        Dom& dom, Solver& solver,
        const setup::LatticeInstanceParams& params, const setup::SteadyStateRunSettings& settings,
        F&& continuation
    ) noexcept {
        auto steady_state_run_policy = lbm::solver::makeDefaultSteadyStateRunPolicy(dom, params.max_it, settings.tol, settings.check_every, settings.log_every);
        return std::forward<F>(continuation)(solver, steady_state_run_policy);
    }

    template <typename Dom, typename Solver, typename F>
    [[nodiscard]] auto finishSteadyStateRun(
        Dom& dom, Solver& solver,
        const setup::LatticeInstanceParams& params, const setup::PlateauSteadyStateRunSettings& settings,
        F&& continuation
    ) noexcept {
        auto plateau_run_policy = lbm::solver::makeDefaultPlateauSteadyStateRunPolicy(
            dom, params.max_it, settings.plateau_tol, settings.lookback, settings.check_every, settings.log_every
        );
        return std::forward<F>(continuation)(solver, plateau_run_policy);
    }

    template <typename Settings>
    class FinishSteadyStateRun {
        public:
            explicit FinishSteadyStateRun(const Settings& settings) noexcept : settings_{settings} {}

            template <typename F>
            auto operator()(auto& dom, auto& solver, const setup::LatticeInstanceParams& p, F&& continuation) const noexcept {
                return finishSteadyStateRun(dom, solver, p, settings_, std::forward<F>(continuation));
            }

        private:
            const Settings& settings_;
    };

} // namespace sim::cases::detail