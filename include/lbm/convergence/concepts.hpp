#pragma once

#include <concepts>
#include <string_view>

#include <lbm/types.hpp>

namespace lbm::convergence {

    template <typename C>
    concept ConvergenceCriterion = requires(const C& c) {
        { c.isConverged()  } noexcept -> std::same_as<bool>;
        { c.currentError() } noexcept -> std::same_as<Real>;
        { c.name()         } noexcept -> std::same_as<std::string_view>;
    };


    template <typename C>
    concept CheckableCriterion = requires(C& c, Iteration it) {
        { c.checkConvergence(it) } noexcept -> std::same_as<bool>;
    };

} // namespace lbm::convergence