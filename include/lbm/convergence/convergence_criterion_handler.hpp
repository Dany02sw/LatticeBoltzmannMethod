#pragma once

#include <utility>

#include <lbm/types.hpp>
#include <lbm/convergence/concepts.hpp>


namespace lbm::convergence {

    template <ConvergenceCriterion Criterion>
    class ConvergenceCriterionHandler {
        public:
            explicit ConvergenceCriterionHandler(Criterion criterion, IterIndex check_every) noexcept :
                criterion_{std::move(criterion)},
                check_every_{check_every} {}

                
            [[nodiscard]] bool check(IterIndex current_iteration) noexcept {
                if (!convergence_reached_ && current_iteration % check_every_ == 0)
                    convergence_reached_ = criterion_.isConverged();
                return convergence_reached_;
            }


        private:
            Criterion criterion_;
            IterIndex check_every_;
            bool      convergence_reached_ = false;

    };

} // namespace lbm::convergence