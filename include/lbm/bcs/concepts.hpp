#pragma once

#include <concepts>

#include <lbm/types.hpp>


namespace lbm::bcs {

    template <typename BC>
    concept DynamicBC = requires(const BC& bc) {
        { BC::D      }          -> std::convertible_to<Dim>;
        { bc.apply() } noexcept -> std::same_as<void>;
    };

} // namespace lbm::bcs