#pragma once

#include <concepts>

#include <grids/validation.hpp>

namespace lbm::convergence {

    template <typename CC, typename G>
    concept ConvergenceCriterion =
        grid::Grid<G> &&
        requires(CC& cc, const G& g) {
            { cc.hasConverged(g) } -> std::same_as<bool>;
        };

} // namespace lbm::convergence