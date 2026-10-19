#pragma once

#include <utility>

#include <tbx/io/print.hpp>

#include <lbm/types.hpp>
#include <lbm/convergence/concepts.hpp>


namespace lbm::convergence {

    template <ConvergenceCriterion Criterion>
    class ConvergenceCriterionHandler {
        public:
            explicit ConvergenceCriterionHandler(Criterion criterion, IterIndex check_every) noexcept :
                criterion_{std::move(criterion)},
                check_every_{check_every} {}

                
            [[nodiscard]] bool checkConvergence(IterIndex current_iteration) noexcept {
                if (!convergence_reached_ && current_iteration % check_every_ == 0) {
                    convergence_reached_ = criterion_.isConverged();
                    tbx::io::print("[Iteration ", current_iteration, "] ", criterion_.name(), "norm=", criterion_.currentError());
                }
                return convergence_reached_;
            }


        private:
            Criterion criterion_;
            IterIndex check_every_;
            bool      convergence_reached_ = false;

    };

} // namespace lbm::convergence