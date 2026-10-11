#pragma once

#include <utility>

#include <alias.hpp>
#include <convergence/validation.hpp>

namespace lbm::convergence {

    template <typename CRITERION>
    class CheckedCriterion{
        public:
            explicit CheckedCriterion(CRITERION c, IterIndex check_every_ = IterIndex{1}) noexcept :
                criterion{std::move(c)}, check_every{check_every_} {}

            template <grid::Grid G>
            bool check(const G& g, IterIndex current_iteration) noexcept {
                if (current_iteration % check_every == 0)
                    last_check = criterion.isConverged(g);
                return last_check;
            }

        private:
            CRITERION criterion;
            IterIndex check_every;
            bool      last_check{false};

    };

} // namespace lbm::convergence