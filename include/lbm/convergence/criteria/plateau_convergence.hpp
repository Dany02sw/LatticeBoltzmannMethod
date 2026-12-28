#pragma once

#include <cmath>
#include <cstddef>
#include <limits>
#include <string_view>
#include <utility>
#include <vector>
#include <concepts>
#include <stdexcept>
#include <algorithm>

#include <lbm/types.hpp>
#include <lbm/convergence/concepts.hpp>
#include <lbm/convergence/criteria/detail/eps.hpp>


namespace lbm::convergence {

    namespace detail {
    
        template <typename C>
        concept RefreshableConvergenceCriterion =
            ConvergenceCriterion<C> &&
            requires(const C& c) {
                { c.computeCurrentError() } noexcept -> std::same_as<void>;
            };
    
    } // namespace detail


    template <detail::RefreshableConvergenceCriterion Criterion>
    class PlateauConvergence {
        public:
            explicit PlateauConvergence(Criterion criterion, Real plateau_tol, Iteration lookback) :
                criterion_{std::move(criterion)},
                plateau_tol_{plateau_tol},
                history_(lookbackInit(lookback), std::numeric_limits<Real>::max()) {}

            [[nodiscard]] bool isConverged() const noexcept {
                criterion_.computeCurrentError();
                const Real error     = criterion_.currentError();
                const Real reference = history_[cursor_];
                history_[cursor_]    = error;
                cursor_              = (cursor_ + 1) % history_.size();
                min_error_           = std::min(min_error_, error);

                if (n_checks_ < history_.size()) {
                    ++n_checks_;
                    return false;
                }

                const Real rate   = std::abs(reference - error) / std::max(detail::eps, reference);
                const Real excess = (error - min_error_) / std::max(detail::eps, min_error_);
                return rate < plateau_tol_ && excess < plateau_tol_;
            }

            [[nodiscard]] Real currentError() const noexcept { return criterion_.currentError(); }
            [[nodiscard]] std::string_view name() const noexcept { return criterion_.name(); }

        private:
            Criterion criterion_;
            Real plateau_tol_;
            mutable std::vector<Real> history_;
            mutable std::size_t cursor_   = 0;
            mutable std::size_t n_checks_ = 0;
            mutable Real min_error_ = std::numeric_limits<Real>::max();

            [[nodiscard]] static std::size_t lookbackInit(Iteration lookback) {
                if (lookback <= 0)
                    throw std::invalid_argument("lookback should be > 0");
                return static_cast<std::size_t>(lookback);
            }
    };

} // namespace lbm::convergence