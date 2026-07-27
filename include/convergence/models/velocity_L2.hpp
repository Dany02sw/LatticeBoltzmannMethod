#pragma once

#include <alias.hpp>
#include <grids/grids.hpp>

namespace lbm::convergence {

    class VelocityL2Norm {
        public:
            VelocityL2Norm(Real tol_, TimeIndex check_every_ = TimeIndex{1}) noexcept :
                tol{tol_}, check_every{check_every_} {}

            template <grid::Grid G>
            [[nodiscard]] bool hasConverged(const G& g) noexcept {
                
            }

        private:
            Real      tol;
            TimeIndex check_every;
            TimeIndex iteration_counter{0};
    };

} // namespace lbm::convergence