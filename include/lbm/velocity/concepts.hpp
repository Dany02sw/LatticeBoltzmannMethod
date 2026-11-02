#pragma once

#include <concepts>

#include <lbm/types.hpp>

namespace lbm::velocity {
    
    template <typename VS>
    concept VelocitySet = 
        std::same_as<std::remove_cvref_t<decltype(VS::num_generators)>, LatticeSize>      &&
        std::same_as<typename decltype(VS::generators_q)::value_type,   PopIndex>         &&
        std::same_as<std::remove_cvref_t<decltype(VS::D)>,              Dim>              &&
        std::same_as<std::remove_cvref_t<decltype(VS::Q)>,              LatticeSize>      &&
        std::same_as<std::remove_cvref_t<decltype(VS::CS2)>,            Real>             &&
        std::same_as<typename decltype(VS::w)::value_type,              Real>             &&
        std::same_as<typename decltype(VS::c)::value_type,              Direction<VS::D>> &&
        std::same_as<typename decltype(VS::opp)::value_type,            PopIndex>;
        
} // namespace lbm::velocity