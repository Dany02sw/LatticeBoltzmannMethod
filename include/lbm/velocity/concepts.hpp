#pragma once

#include <concepts>

#include <lbm/types.hpp>

namespace lbm::velocity {
    
    template <typename VS>
    concept VelocitySet = 
        std::same_as<std::remove_cvref_t<decltype(VS::D)>,       Dim>         &&
        std::same_as<std::remove_cvref_t<decltype(VS::Q)>,       LatticeSize> &&
        std::same_as<std::remove_cvref_t<decltype(VS::CS2)>,     Real>        &&
        std::same_as<typename decltype(VS::weights)::value_type, Real>        &&
        std::same_as<typename decltype(VS::directions)::value_type, Direction<VS::D>>;
        
} // namespace lbm::velocity