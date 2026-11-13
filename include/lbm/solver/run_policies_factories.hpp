#pragma once

#include <utility>

#include <lbm/types.hpp>
#include <lbm/solver/concepts.hpp>
#include <lbm/convergence/concepts.hpp>
#include <lbm/convergence/default_convergence_criterion_factory.hpp>
#include <lbm/grid/concepts.hpp>


namespace lbm::solver {

    [[nodiscard]] constexpr auto makeFixedIterationRunPolicy(Iteration n_step) noexcept {
        return [n_step] (AdvancableSolver auto& solver) noexcept -> void { solver.advance(n_step); };
    }


    template <convergence::CheckableCriterion Crit>
    class SteadyStateExecutionPolicy {
        public:
            explicit SteadyStateExecutionPolicy(Crit crit, Iteration max_it) :
                crit_{std::move(crit)}, max_it_{max_it} {}

            void operator()(SteadyStateSolver<Crit> auto& solver) noexcept { solver.solve(crit_, max_it_); }

            [[nodiscard]] const Crit& criterion() const noexcept { return crit_; }
        
        private:
            Crit crit_;
            Iteration max_it_;
    };

    template <convergence::CheckableCriterion Crit>
    [[nodiscard]] constexpr auto makeSteadyStateRunPolicy(Crit crit, Iteration max_it) {
        return SteadyStateExecutionPolicy<Crit>{std::move(crit), max_it};
    } 
    

    template <grid::MacroStateProvider Dom>
    [[nodiscard]] constexpr auto makeDefaultSteadyStateRunPolicy(
        Dom& dom,
        Iteration max_it, Real tol, Iteration check_every, Iteration log_every
    ) noexcept {
        return makeSteadyStateRunPolicy(
            convergence::makeDefaultConvergenceCriterion(dom, tol, check_every, log_every),
            max_it
        );
    }

} // namespace lbm::solver