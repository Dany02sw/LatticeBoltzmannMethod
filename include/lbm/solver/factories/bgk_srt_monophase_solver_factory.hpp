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
#include <lbm/collision/factories/bgk_srt_factory.hpp>
#include <lbm/solver/monophase_solver.hpp>


namespace lbm::solver {

    template <
        velocity::VelocitySet VS, grid::Layout<VS::D> L, bcs::DynamicBC DynBCs,
        grid::GridScalarField<VS::D> Rho0, grid::GridVectorField<VS::D> U0
    >
    [[nodiscard]] auto makeBgkSrtMonophaseSolver(
        domain::Domain<VS, L, DynBCs>& dom, Real nu,
        const moments::InitialMacroState<VS, Rho0, U0>& ic,
        forcing::ForcingScheme<VS> auto forcing_scheme = forcing::NoForcing<VS>{}
    ) {
        auto [bgk_eq, srt_collision] = collision::makeBgkSrt<VS>(nu);
        return MonophaseSolver{dom, std::move(bgk_eq), std::move(srt_collision), std::move(forcing_scheme), ic};
    }

} // namespace lbm::solver