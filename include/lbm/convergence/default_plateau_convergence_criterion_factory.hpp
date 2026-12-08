#pragma once

#include <utility>

#include <lbm/types.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/convergence/criteria/velocity_convergence.hpp>
#include <lbm/convergence/criteria/plateau_convergence.hpp>
#include <lbm/convergence/convergence_criterion_handler.hpp>

namespace lbm::convergence {

    template <grid::FluidInfoProvider Dom>
    [[nodiscard]] constexpr auto makeDefaultPlateauConvergenceCriterion(
        const Dom& dom,
        Real plateau_tol, Iteration lookback, Iteration check_every, Iteration log_every
    ) {
        VelocityConvergence velocity_convergence_l2{dom.macroState(), dom.topology().fluid_nodes, Real(0)}; // tol unused: only currentError() is read
        PlateauConvergence  plateau{std::move(velocity_convergence_l2), plateau_tol, lookback};
        return ConvergenceCriterionHandler{std::move(plateau), check_every, log_every};
    }

} // namespace lbm::convergence