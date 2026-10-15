#pragma once

#include <utility>

#include <lbm/types.hpp>
#include <lbm/convergence/concepts.hpp>
#include <lbm/grid/fields/populations_buffer.hpp>
#include <lbm/grid/grid.hpp>

namespace lbm::convergence {

    template <typename Criterion>
    class CheckedCriterion{
        public:
            explicit CheckedCriterion(Criterion c, IterIndex check_every_ = IterIndex{1}) noexcept :
                criterion{std::move(c)},
                check_every{check_every_} {}

                
            [[nodiscard]] bool check(const grid::Grid& g, IterIndex current_iteration) noexcept {
                if (current_iteration % check_every == 0)
                    last_check = criterion.isConverged(g);
                return last_check;
            }

        private:
            Criterion criterion;
            IterIndex check_every;
            bool      last_check{false};

    };

} // namespace lbm::convergence