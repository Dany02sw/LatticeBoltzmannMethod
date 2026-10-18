#pragma once

#include <utility>
#include <tuple>
#include <algorithm>
#include <array>
#include <functional>

#include <lbm/types.hpp>
#include <lbm/convergence/concepts.hpp>


namespace lbm::convergence {

    enum class CombineMode { All, Any };

    template <CombineMode Mode, CheckableCriterion... Criteria>
    class ConvergenceGroup {
        public:
            explicit ConvergenceGroup(Criteria... criteria) noexcept :
                criteria_{std::move(criteria)...} {}


            [[nodiscard]] bool checkConvergence(IterIndex current_iteration) noexcept {
                return std::apply(
                    [current_iteration](auto&... c) { return combineCriteria(current_iteration, c...); }, 
                    criteria_
                );
            }


        private:
            std::tuple<Criteria...> criteria_;

            template <typename... C>
            [[nodiscard]] static bool combineCriteria(IterIndex current_iteration, C&... c) noexcept {
                std::array<bool, sizeof...(C)> result{c.checkConvergence(current_iteration)...};
                if constexpr (Mode == CombineMode::All)
                    return std::all_of(result.begin(), result.end(), std::identity{});
                else if constexpr (Mode == CombineMode::Any)
                    return std::any_of(result.begin(), result.end(), std::identity{});
            }
    };

} // namespace lbm::convergence