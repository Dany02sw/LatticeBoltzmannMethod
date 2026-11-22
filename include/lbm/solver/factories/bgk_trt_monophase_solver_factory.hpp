#pragma once

#include <utility>

#include <lbm/types.hpp>
#include <lbm/domain/domain.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/bcs/concepts.hpp>
#include <lbm/moments/initial_macro_state.hpp>
#include <lbm/forcing/concepts.hpp>
#include <lbm/forcing/schemes/no_forcing.hpp>
#include <lbm/collision/factories/bgk_trt_factory.hpp>
#include <lbm/solver/monophase_solver.hpp>


namespace lbm::solver {

    template <
        collision::MagicNumber MN = collision::MagicNumber::StraightWall, velocity::VelocitySet VS, 
        grid::Layout<VS::D> L, bcs::DynamicBC DynBCs,
        grid::GridScalarField<VS::D> Rho0, grid::GridVectorField<VS::D> U0
    >
    [[nodiscard]] auto makeBgkTrtMonophaseSolver(
        domain::Domain<VS, L, DynBCs>& dom, Real nu,
        const moments::InitialMacroState<VS, Rho0, U0>& ic,
        forcing::ForcingScheme<VS> auto forcing_scheme = forcing::NoForcing<VS>{}
    ) {
        auto [bgk_eq, trt_collision] = collision::makeBgkTrt<VS, MN>(nu);
        return MonophaseSolver{dom, std::move(bgk_eq), std::move(trt_collision), std::move(forcing_scheme), ic};
    }

} // namespace lbm::solver