#pragma once

#include <tbx/io/print.hpp>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/postprocess/errors/errors.hpp>
#include <lbm/postprocess/errors/grid_errors.hpp>
#include <lbm/grid/utils/eval_on_grid.hpp>
#include <lbm/collision/concepts.hpp>
#include <lbm/equilibrium/concepts.hpp>
#include <lbm/forcing/concepts.hpp>
#include <lbm/moments/initial_macro_state.hpp>
#include <lbm/solver/monophase_solver.hpp>
#include <lbm/bcs/concepts.hpp>

#include <sim/run.hpp>
#include <sim/utils/time_execution.hpp>

namespace sim::validation {

    template <
        lbm::velocity::VelocitySet                     VS,
        lbm::grid::Layout<VS::D>                       L,
        lbm::bcs::DynamicBC                            DynBCs,
        lbm::equilibrium::EquilibriumPolicy            Eq,
        lbm::forcing::ForcingScheme<VS>                F,
        lbm::collision::CollisionalOperator<VS, F, Eq> Coll,
        lbm::grid::GridScalarField<VS::D>              Rho0,
        lbm::grid::GridVectorField<VS::D>              U0,
        lbm::grid::GridVectorField<VS::D>              UEx,
        typename                                       ExecStrategy
    >
    [[nodiscard]] lbm::postprocess::Errors runInstance(
        lbm::domain::Domain<VS, L, DynBCs>& domain,
        Eq eq_policy, F forcing_scheme, Coll collisional_operator,
        const lbm::moments::InitialMacroState<VS, Rho0, U0>& ic,
        UEx&& u_ex_fn, lbm::Real error_weight,
        ExecStrategy&& exec
    ) {
        runMonophase(domain, eq_policy, forcing_scheme, collisional_operator, ic, exec);
        const lbm::GridBuffer<lbm::Field<VS::D>> u_ex_grid = lbm::grid::evalOnGrid<VS::D, lbm::Field<VS::D>>(domain.layout(), u_ex_fn);        
        return lbm::postprocess::gridErrors(domain.macroState().velocityField(), u_ex_grid, error_weight);
    }


} // namespace sim::validation