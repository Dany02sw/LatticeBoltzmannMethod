#pragma once

#include <concepts>

#include <lbm/grid/concepts.hpp>

namespace lbm::convergence {

    template <typename CC, typename G>
    concept ConvergenceCriterion =
        grid::Grid<G> &&
        requires(CC& cc, const G& g) {
            { cc.isConverged(g) } -> std::same_as<bool>;
        };

} // namespace lbm::convergence