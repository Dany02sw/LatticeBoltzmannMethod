#pragma once

#include <utility>

#include <lbm/types.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/convergence/convergence_criterion_handler.hpp>
#include <lbm/convergence/criteria/velocity_convergence.hpp>


namespace lbm::convergence {

    template <grid::MacroStateProvider Dom>
    [[nodiscard]] constexpr auto makeDefaultConvergenceCriterion(
        const Dom& dom,
        Real tol, Iteration check_every, Iteration log_every
    ) noexcept {
        VelocityConvergence velocity_convergence_l2{dom.macroState(), tol};
        return ConvergenceCriterionHandler{std::move(velocity_convergence_l2), check_every, log_every};
    }

} // namespace lbm::convergence