#pragma once

#include <utility>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/collision/concepts.hpp>
#include <lbm/equilibrium/concepts.hpp>
#include <lbm/forcing/concepts.hpp>
#include <lbm/solver/monophase_solver.hpp>
#include <lbm/solver/concepts.hpp>
#include <lbm/solver/run_timed.hpp>
#include <lbm/bcs/concepts.hpp>

#include <sim/runners/run_monophase_instance.hpp>


namespace sim::validation {

    template <
        lbm::velocity::VelocitySet VS, lbm::grid::Layout<VS::D> L, lbm::bcs::DynamicBC DynBCs,
        lbm::equilibrium::EquilibriumPolicy<VS::D> Eq, lbm::forcing::ForcingScheme<VS> F,
        lbm::collision::CollisionalOperator<VS, F, Eq> Coll,
        typename ExecStrategy, typename ComputeErrorsFn
    >
    [[nodiscard]] auto runMonophaseValidatedInstance(
        lbm::solver::MonophaseSolver<VS, L, Eq, F, Coll, DynBCs>& monophase_solver,
        ExecStrategy&& exec, ComputeErrorsFn&& compute_errors
    ) {
        runners::runMonophaseInstance(monophase_solver, std::forward<ExecStrategy>(exec));
        return std::forward<ComputeErrorsFn>(compute_errors)(monophase_solver.domain());
    }

} // namespace sim::validation