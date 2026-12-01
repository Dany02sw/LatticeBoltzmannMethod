#pragma once

#include <utility>

#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/utils/constant_field.hpp>
#include <lbm/moments/macro_state_field.hpp>

namespace lbm::moments {

    template <
        velocity::VelocitySet VS,
        grid::GridScalarField<VS::D> Rho0,
        grid::GridVectorField<VS::D> U0
    >
    using InitialMacroState = MacroStateFields<VS, Rho0, U0>;

    template <velocity::VelocitySet VS, grid::GridScalarField<VS::D> Rho0, grid::GridVectorField<VS::D> U0>
    [[nodiscard]] auto makeInitialMacroState(Rho0 rho_0_fn, U0 u_0_fn) noexcept {
        return makeMacroStateFields<VS>(std::move(rho_0_fn), std::move(u_0_fn));
    }

    template <velocity::VelocitySet VS>
    [[nodiscard]] auto makeConstantInitialMacroState(Real rho_0, Field<VS::D> u_0) noexcept {
        return makeConstantMacroStateField<VS>(rho_0, std::move(u_0));
    }

    template <velocity::VelocitySet VS, grid::GridVectorField<VS::D> U0>
    [[nodiscard]] auto makeConstantDensityInitialMacroState(Real rho_0, U0 u_0_fn) noexcept {
        return makeConstantDensityMacroStateField<VS>(rho_0, std::move(u_0_fn));
    }

    template <velocity::VelocitySet VS, grid::GridScalarField<VS::D> Rho0>
    [[nodiscard]] auto makeConstantVelocityInitialMacroState(Rho0 rho_0_fn, Field<VS::D> u_0) noexcept {
        return makeConstantVelocityMacroStateField<VS>(std::move(rho_0_fn), std::move(u_0));
    }

} // namespace lbm::moments