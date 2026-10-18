#pragma once

#include <concepts>

#include <lbm/types.hpp>

namespace lbm::convergence {

    template <typename C>
    concept ConvergenceCriterion = requires(const C& c) {
        { c.isConverged() } noexcept -> std::same_as<bool>;
    };


    template <typename C>
    concept CheckableCriterion = requires(C& c, IterIndex it) {
        { c.check(it) } noexcept -> std::same_as<bool>;
    };

} // namespace lbm::convergence