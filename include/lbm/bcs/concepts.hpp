#pragma once

#include <concepts>

#include <lbm/types.hpp>


namespace lbm::bcs {

    template <typename D>
    concept DynamicBoundaryConditionSet = requires(const D& d) {
        { d.apply() } noexcept -> std::same_as<void>;
    };

} // namespace lbm::bcs