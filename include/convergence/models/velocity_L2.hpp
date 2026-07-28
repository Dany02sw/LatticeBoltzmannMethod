#pragma once

#include <cmath>

#include <alias.hpp>
#include <linalg/linalg.hpp>
#include <grids/grids.hpp>
#include <velocity/velocity.hpp>

namespace lbm::convergence {

    enum class NormType        { L1, L2, LInf };
    enum class ConvergenceMode { ABSOLUTE, RELATIVE };

    template <velocity::VelocitySet VS, NormType = NormType::L2, ConvergenceMode = ConvergenceMode::RELATIVE>
    class VelocityNorm {
        public:
            VelocityNorm(Real tol_, IterIndex check_every_ = IterIndex{1}) noexcept :
                tol{tol_}, check_every{check_every_} {}

            template <grid::Grid G>
            [[nodiscard]] bool hasConverged(const G& g, IterIndex current_iteration) const noexcept {
                if (!(current_iteration % check_every))
                    return L2NormGrid(g.velocityField()) < tol;
                return false;
            }

        private:
            Real      tol;
            IterIndex check_every;
            IterIndex iteration_counter{0};

            Real L2NormGrid(const std::vector<Field<VS::D>>& u) const noexcept {
                Real L2_norm{0};
                for(Index node{0}; node < GridSize(u.size()); ++node)
                    L2_norm += inner(u[node], u[node]);
                return std::sqrt(L2_norm);
            }
    };

} // namespace lbm::convergence