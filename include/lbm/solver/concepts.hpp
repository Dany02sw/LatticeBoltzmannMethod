#pragma once

#include <concepts>

#include <lbm/types.hpp>
#include <lbm/convergence/concepts.hpp>


namespace lbm::solver {

    template <typename S>
    concept AdvancableSolver = requires (S& s, Iteration n_steps) {
        { s.advance(n_steps) } noexcept -> std::same_as<Iteration>;
    };


    template <typename S, typename C>
    concept SteadyStateSolver = 
        convergence::CheckableCriterion<C> &&
        requires (S& s, C& convergence_handler, Iteration max_it) {
            { s.solve(convergence_handler, max_it) } noexcept -> std::same_as<Iteration>;
        };


    template <typename P, typename S>
    concept RunPolicy = requires (P& policy, S& solver) {
        { policy(solver) } noexcept -> std::same_as<Iteration>;
    };

} // namespace lbm::solver