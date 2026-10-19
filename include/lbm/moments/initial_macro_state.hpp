#pragma once

#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>

namespace lbm::moments {

    template <
        velocity::VelocitySet VS,
        grid::GridScalarField<VS::D> Rho0,
        grid::GridVectorField<VS::D> U0
    >
    struct InitialMacroState {

    };

} // namespace lbm::moments