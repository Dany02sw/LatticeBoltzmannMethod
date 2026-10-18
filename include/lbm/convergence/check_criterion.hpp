#pragma once

#include <utility>
#include <concepts>

#include <lbm/types.hpp>
#include <lbm/grid/fields/populations_buffer.hpp>
#include <lbm/grid/grid.hpp>

namespace lbm::convergence {

    namespace detail {
    
        template <typename C>
        concept ConvergenceCriterion = requires(const C& c) {
            { c.isConverged() } noexcept -> std::same_as<bool>;
        };
    
    } // namespace detail


    template <detail::ConvergenceCriterion Criterion>
    class CheckedCriterion{
        public:
            explicit CheckedCriterion(Criterion criterion, IterIndex check_every) noexcept :
                criterion_{std::move(criterion)},
                check_every_{check_every} {}

                
            [[nodiscard]] bool check(IterIndex current_iteration) noexcept {
                if (current_iteration % check_every_ == 0)
                    last_check_ = criterion_.isConverged();
                return last_check_;
            }


        private:
            Criterion criterion_;
            IterIndex check_every_;
            bool      last_check_ = false;

    };

} // namespace lbm::convergence