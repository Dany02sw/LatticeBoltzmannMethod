#pragma once

#include <concepts>
#include <utility>

namespace lbm::velocity {
    
    template <typename VS>
    concept VelocitySet = 
        std::same_as<std::remove_cvref_t<decltype(VS::D)>,          int> &&
        std::same_as<std::remove_cvref_t<decltype(VS::Q)>,          int> &&
        std::same_as<std::remove_cvref_t<decltype(VS::CS2)>,     double> &&
        std::same_as<typename decltype(VS::weights)::value_type, double>;


    template <typename VS>
    concept VelocitySet1D = 
        VelocitySet<VS> && 
        std::same_as<typename decltype(VS::cx)::value_type, int>;


    template <typename VS>
    concept VelocitySet2D = 
        VelocitySet1D<VS> &&
        std::same_as<typename decltype(VS::cy)::value_type, int>;


    template <typename VS>
    concept VelocitySet3D = 
        VelocitySet2D<VS> &&
        std::same_as<typename decltype(VS::cz)::value_type, int>;

        
} // namespace lbm::velocity