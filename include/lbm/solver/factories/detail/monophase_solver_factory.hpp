#pragma once

#include <utility>

#include <lbm/types.hpp>
#include <lbm/domain/domain.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/bcs/concepts.hpp>
#include <lbm/moments/initial_macro_state.hpp>
#include <lbm/forcing/concepts.hpp>
#include <lbm/equilibrium/concepts.hpp>
#include <lbm/collision/collisional_operator_factory.hpp>
#include <lbm/collision/concepts.hpp>
#include <lbm/solver/monophase_solver.hpp>


namespace lbm::solver::detail {

    template <
        velocity::VelocitySet VS,
        equilibrium::EquilibriumPolicy EqPolicy, collision::ConstructibleFromViscosity Coll
    >
        requires equilibrium::ConstructibleFromReferenceDensity<EqPolicy>
    struct MonophaseSolverFactory {
        template<
            grid::Layout<VS::D> L, bcs::DynamicBC DynBCs,
            grid::GridScalarField<VS::D> Rho0, grid::GridVectorField<VS::D> U0
        >
        [[nodiscard]] static auto make(
            domain::Domain<VS, L, DynBCs>& dom, Real rho_0, Real nu,
            const moments::InitialMacroState<VS, Rho0, U0>& ic,
            forcing::ForcingScheme<VS> auto forcing_scheme
        ) {
            auto [eq_policy, coll] = collision::makeCollisionalOperator<EqPolicy, Coll>(rho_0, nu);
            return MonophaseSolver{dom, std::move(eq_policy), std::move(coll), std::move(forcing_scheme), ic};
        }
    };

} // namespace lbm::solver::detail