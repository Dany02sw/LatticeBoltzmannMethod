#pragma once

#include <utility>
#include <tuple>

#include <alias.hpp>
#include <grids/validation.hpp>

namespace lbm::convergence {

    enum class CombineMode { All, Any };

    template <CombineMode MODE, typename... CRITERIA>
    class ConvergenceGroup{
        public:
            explicit ConvergenceGroup(CRITERIA... criteria_) noexcept :
                criteria{std::move(criteria_)...} {}

            template <grid::Grid G>
            bool checkConvergence(const G& g, IterIndex current_iteration) {
                return std::apply(
                    [this, &g, current_iteration](auto&... c) {
                        return this->applyVariadicCheck(g, current_iteration, c...);
                    }, 
                    criteria
                );
            }

        private:
            std::tuple<CRITERIA...> criteria;

            template <grid::Grid G, typename... C>
            bool applyVariadicCheck(const G& g, IterIndex current_iteration, C&... c) {
                if constexpr (MODE == CombineMode::All)
                    return (c.isConverged(g, current_iteration) && ...);
                else if constexpr (MODE == CombineMode::Any)
                    return (c.isConverged(g, current_iteration) || ...);
            }
    };

} // namespace lbm::convergence