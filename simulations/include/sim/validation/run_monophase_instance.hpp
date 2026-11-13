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
#include <lbm/postprocess/errors/errors.hpp>

#include <sim/validation/compute_velocity_errors.hpp>


namespace sim::validation {

    template <
        lbm::velocity::VelocitySet                     VS,
        lbm::grid::Layout<VS::D>                       L,
        lbm::bcs::DynamicBC                            DynBCs,
        lbm::equilibrium::EquilibriumPolicy            Eq,
        lbm::forcing::ForcingScheme<VS>                F,
        lbm::collision::CollisionalOperator<VS, F, Eq> Coll,
        lbm::grid::GridVectorField<VS::D>              UEx,
        typename                                       ExecStrategy
    >
    [[nodiscard]] lbm::postprocess::Errors runMonophaseInstance(
        lbm::solver::MonophaseSolver<VS, L, Eq, F, Coll, DynBCs>& monophase_solver,
        UEx&& u_ex_fn, lbm::Real error_weight,
        ExecStrategy&& exec
    ) {
        lbm::solver::logElapsedTime(lbm::solver::runTimed(monophase_solver, exec));
        return computeVelocityErrors(monophase_solver.domain(), std::forward<UEx>(u_ex_fn), error_weight);
    }

} // namespace sim::validation