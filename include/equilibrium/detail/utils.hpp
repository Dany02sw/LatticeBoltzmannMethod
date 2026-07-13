#pragma once

#include <type_traits>
#include <array>

#include <velocity/validation.hpp>

namespace lbm::equilibrium {

    /// @brief Build a std::array with the components of the velocity index q, with dimension dispatch
    /// @tparam VS : velocity set
    /// @param q   : velocity index
    /// @return std::array<int, Dimension>  
    template <velocity::VelocitySet VS>
    constexpr std::array<int, VS::D> velocityVector(int q){
        if constexpr(VS::D == 1) return { VS::cx[q] };
        if constexpr(VS::D == 2) return { VS::cx[q], VS::cy[q] };
        if constexpr(VS::D == 3) return { VS::cx[q], VS::cy[q], VS::cz[q] };
    }

} // namespace lbm::equilibrium