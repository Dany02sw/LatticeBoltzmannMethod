#pragma once

#include <concepts>

#include <lbm/types.hpp>

namespace lbm::velocity {
    
    template <typename VS>
    concept VelocitySet = 
        std::same_as<std::remove_cvref_t<decltype(VS::D)>,       Dim> &&
        std::same_as<std::remove_cvref_t<decltype(VS::Q)>,       LatticeSize> &&
        std::same_as<std::remove_cvref_t<decltype(VS::CS2)>,     Real> &&
        std::same_as<typename decltype(VS::weights)::value_type, Real>;


    template <typename VS>
    concept VelocitySet1D = 
        VelocitySet<VS> && 
        std::same_as<typename decltype(VS::cx)::value_type, DirComp>;


    template <typename VS>
    concept VelocitySet2D = 
        VelocitySet1D<VS> &&
        std::same_as<typename decltype(VS::cy)::value_type, DirComp>;


    template <typename VS>
    concept VelocitySet3D = 
        VelocitySet2D<VS> &&
        std::same_as<typename decltype(VS::cz)::value_type, DirComp>;

        
} // namespace lbm::velocity