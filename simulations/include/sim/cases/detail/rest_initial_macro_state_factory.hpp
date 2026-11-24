#pragma once

#include <lbm/types.hpp>
#include <lbm/moments/initial_macro_state.hpp>
#include <lbm/velocity/concepts.hpp>


namespace sim::cases::detail {

    template <lbm::velocity::VelocitySet VS>
    [[nodiscard]] auto makeRestInitialMacroState(lbm::Real rho_0) noexcept {
        return lbm::moments::makeConstantInitialMacroState<VS>(rho_0, lbm::Field<VS::D>{});
    }

} // namespace sim::cases::detail