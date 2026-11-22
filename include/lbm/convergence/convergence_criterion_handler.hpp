#pragma once

#include <utility>

#include <tbx/io/print.hpp>

#include <lbm/types.hpp>
#include <lbm/convergence/concepts.hpp>


namespace lbm::convergence {

    template <ConvergenceCriterion Criterion>
    class ConvergenceCriterionHandler {
        public:
            explicit ConvergenceCriterionHandler(Criterion criterion, Iteration check_every, Iteration log_every) noexcept :
                criterion_{std::move(criterion)},
                check_every_{check_every},
                log_every_{log_every} {}

                
            [[nodiscard]] bool checkConvergence(Iteration current_iteration) noexcept {
                if (!convergence_reached_ && current_iteration % check_every_ == 0)
                    convergence_reached_ = criterion_.isConverged();
                if (current_iteration % log_every_ == 0) [[unlikely]]
                    tbx::io::print("[Iteration ", current_iteration, "] ", "||e||_", criterion_.name(), " = ", criterion_.currentError());

                return convergence_reached_;
            }


        private:
            Criterion criterion_;
            Iteration check_every_;
            Iteration log_every_;
            bool      convergence_reached_ = false;

    };

} // namespace lbm::convergence