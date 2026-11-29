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


namespace sim::runners {

    template <
        lbm::velocity::VelocitySet                     VS,
        lbm::grid::Layout<VS::D>                       L,
        lbm::bcs::DynamicBC                            DynBCs,
        lbm::equilibrium::EquilibriumPolicy            Eq,
        lbm::forcing::ForcingScheme<VS>                F,
        lbm::collision::CollisionalOperator<VS, F, Eq> Coll,
        typename                                       ExecStrategy
    >
    void runMonophaseInstance(
        lbm::solver::MonophaseSolver<VS, L, Eq, F, Coll, DynBCs>& monophase_solver,
        ExecStrategy&& exec
    ) {
        lbm::solver::logElapsedTime(
            lbm::solver::runTimed(monophase_solver, std::forward<decltype(exec)>(exec)),
            monophase_solver.domain().nFluidNodes()
        );
    }

} // namespace sim::runners