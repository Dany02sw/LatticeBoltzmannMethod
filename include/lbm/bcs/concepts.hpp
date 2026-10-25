#pragma once

#include <concepts>

#include <lbm/types.hpp>


namespace lbm::bcs {

    template <typename BCSet, Dim D>
    concept BoundaryConditionSet = requires(const BCSet& d) {
        { d.applyBoundaryConditions() } noexcept -> std::same_as<void>;
        { d.solidNodes()              }          -> std::same_as<std::vector<Coords<D>>>;
    };

} // namespace lbm::bcs