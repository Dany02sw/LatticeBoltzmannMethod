#pragma once

#include <utility>

#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/utils/constant_field.hpp>

namespace lbm::moments {

    template <
        velocity::VelocitySet VS,
        grid::GridScalarField<VS::D> Rho0,
        grid::GridVectorField<VS::D> U0
    >
    class MacroStateFields {
        public:
            explicit MacroStateFields(Rho0 rho_0, U0 u_0) noexcept :
                rho_0_{std::move(rho_0)},
                u_0_{std::move(u_0)} {}

            [[nodiscard]] Real         rho0(const Coords<VS::D>& coords) const noexcept { return rho_0_(coords); }
            [[nodiscard]] Field<VS::D> u0(const Coords<VS::D>& coords)   const noexcept { return u_0_(coords);   }


        private:
            const Rho0 rho_0_;
            const U0   u_0_;

    };


    template <velocity::VelocitySet VS>
    [[nodiscard]] auto makeConstantMacroStateField(Real rho_0, Field<VS::D> u_0) noexcept {
        auto rho_0_fn = utils::constantField<VS>(rho_0);
        auto u_0_fn   = utils::constantField<VS>(u_0);
        return MacroStateFields<VS, decltype(rho_0_fn), decltype(u_0_fn)>{std::move(rho_0_fn), std::move(u_0_fn)};
    }

    template <velocity::VelocitySet VS, grid::GridVectorField<VS::D> U0>
    [[nodiscard]] auto makeConstantDensityMacroStateField(Real rho_0, U0 u_0_fn) noexcept {
        auto rho_0_fn = utils::constantField<VS>(rho_0);
        return MacroStateFields<VS, decltype(rho_0_fn), U0>{std::move(rho_0_fn), std::move(u_0_fn)};
    }

    template <velocity::VelocitySet VS, grid::GridScalarField<VS::D> Rho0>
    [[nodiscard]] auto makeConstantVelocityMacroStateField(Rho0 rho_0_fn, Field<VS::D> u_0) noexcept {
        auto u_0_fn = utils::constantField<VS>(u_0);
        return MacroStateFields<VS, Rho0, decltype(u_0_fn)>{std::move(rho_0_fn), std::move(u_0_fn)};
    }
    

    template <
        velocity::VelocitySet VS,
        grid::GridScalarField<VS::D> Rho0,
        grid::GridVectorField<VS::D> U0
    >
    using InitialMacroState = MacroStateFields<VS, Rho0, U0>;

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