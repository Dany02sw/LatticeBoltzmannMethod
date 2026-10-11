#pragma once

#include <cmath>

#include <alias.hpp>
#include <linalg/linalg.hpp>
#include <grids/grids.hpp>
#include <velocity/velocity.hpp>

namespace lbm::convergence {

    enum class NormType                  { L1, L2, LInf };
    enum class ConvergenceMode           { Asolute, Relative };
    enum class RelativeIncrementMode     { FieldDifference, NormIncrement };
    enum class RelativeIncrementFallback { EpsilonFloor, SwitchToAbsolute };

    template <
        velocity::VelocitySet     VS,
        NormType                  NORM = NormType::L2,
        ConvergenceMode           MODE = ConvergenceMode::Relative,
        RelativeIncrementMode     RI   = RelativeIncrementMode::FieldDifference,
        RelativeIncrementFallback RF   = RelativeIncrementFallback::EpsilonFloor
    >
    class VelocityNorm {
        public:
            VelocityNorm(Real tol_) noexcept :
                tol{tol_} {}

            template <grid::Grid G>
            [[nodiscard]] bool isConverged(const G& g, IterIndex current_iteration) const noexcept {
                /*TODO*/
            }

        private:
            static constexpr Real EPS{1e-14};
            Real tol;
            bool has_previous{false};
            std::vector<Field<VS::D>> previous;

            Real L2NormGrid(const std::vector<Field<VS::D>>& u) const noexcept {
                Real L2_norm{0};
                for(Index node{0}; node < GridSize(u.size()); ++node)
                    L2_norm += inner(u[node], u[node]);
                return std::sqrt(L2_norm);
            }
    };

} // namespace lbm::convergence