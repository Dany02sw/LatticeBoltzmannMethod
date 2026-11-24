#pragma once

#include <utility>
#include <filesystem>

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
#include <lbm/postprocess/io/macro_state_vtk_writer.hpp>

#include <sim/runners/run_monophase_instance.hpp>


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
    void runMonophaseForwardInstance(
        lbm::solver::MonophaseSolver<VS, L, Eq, F, Coll, DynBCs>& monophase_solver,
        ExecStrategy&& exec,
        const std::filesystem::path& vtk_path, lbm::Real dx = lbm::Real(1) 
    ) {
        runMonophaseInstance(monophase_solver, std::forward<ExecStrategy>(exec));
        lbm::postprocess::writeMacroStateVtk(vtk_path, monophase_solver.domain(), dx);
    }

} // namespace sim::runners