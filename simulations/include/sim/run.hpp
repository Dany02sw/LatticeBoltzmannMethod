#pragma once

#include <tbx/io/print.hpp>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/grid.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/grid/boundary_resolver_concept.hpp>
#include <lbm/collision/concepts.hpp>
#include <lbm/equilibrium/concepts.hpp>
#include <lbm/forcing/concepts.hpp>
#include <lbm/moments/initial_macro_state.hpp>
#include <lbm/solver/monophase_solver.hpp>
#include <lbm/bcs/concepts.hpp>
#include <lbm/bcs/dynamic_domain_bcs.hpp>

#include <sim/utils/time_execution.hpp>


namespace sim {

    template <
        lbm::velocity::VelocitySet                     VS,
        lbm::grid::Layout<VS::D>                       L,
        lbm::grid::BoundaryResolver<VS, L>             BR,
        lbm::equilibrium::EquilibriumPolicy            Eq,
        lbm::forcing::ForcingScheme<VS>                F,
        lbm::collision::CollisionalOperator<VS, F, Eq> Coll,
        lbm::bcs::DynamicBC                            DynBCs = lbm::bcs::NoDynamicDomainBCs<VS::D>,
        lbm::grid::GridScalarField<VS::D>              Rho0,
        lbm::grid::GridVectorField<VS::D>              U0,
        typename                                       ExecStrategy
    >
    lbm::Real runMonophase(
        lbm::grid::Grid<VS, L>& grid, BR boundary_resolver,
        Eq eq_policy, F forcing_scheme, Coll collisional_operator,
        const lbm::moments::InitialMacroState<VS, Rho0, U0>& ic,
        ExecStrategy&& exec,
        const lbm::GridBuffer<lbm::Coords<VS::D>>& solid_nodes = {},
        DynBCs dynamic_bcs = DynBCs{}
    ) {
        lbm::solver::MonophaseSolver monophase_solver{
            grid,
            eq_policy,
            collisional_operator,
            forcing_scheme,
            ic,
            boundary_resolver,
            solid_nodes,
            dynamic_bcs
        };
        
        const lbm::Real elapsed_count = utils::timeRun(monophase_solver, exec);
        tbx::io::print("Elapsed time:", elapsed_count, " s\n");
        return elapsed_count;
    }


} // namespace sim