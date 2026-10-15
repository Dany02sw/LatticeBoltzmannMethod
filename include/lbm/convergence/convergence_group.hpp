#pragma once

#include <utility>
#include <tuple>

#include <lbm/types.hpp>

namespace lbm::convergence {

    enum class CombineMode { All, Any };

    template <CombineMode Mode, typename... Criteria>
    class ConvergenceGroup{
        public:
            explicit ConvergenceGroup(Criteria... criteria_) noexcept :
                criteria{std::move(criteria_)...} {}

            [[nodiscard]] bool checkConvergence(const G& g, IterIndex current_iteration) {
                return std::apply(
                    [this, &g, current_iteration](auto&... c) {
                        return this->applyVariadicCheck(g, current_iteration, c...);
                    }, 
                    criteria
                );
            }

        private:
            std::tuple<Criteria...> criteria;

            template <typename... C>
            [[nodiscard]] bool applyVariadicCheck(const G& g, IterIndex current_iteration, C&... c) {
                if constexpr (Mode == CombineMode::All)
                    return (c.isConverged(g, current_iteration) && ...);
                else if constexpr (Mode == CombineMode::Any)
                    return (c.isConverged(g, current_iteration) || ...);
            }
    };

} // namespace lbm::convergence