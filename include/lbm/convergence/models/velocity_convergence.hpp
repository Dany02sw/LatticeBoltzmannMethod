#pragma once

#include <cmath>

#include <lbm/types.hpp>
#include <lbm/linalg/linalg.hpp>
#include <lbm/grid/fields/populations_buffer.hpp>
#include <lbm/velocity/concepts.hpp>

namespace lbm::convergence {

    enum class NormKind                  { L1, L2, LInf };
    enum class ConvergenceMode           { Asolute, Relative };
    enum class RelativeIncrementMode     { FieldDifference, NormIncrement };
    enum class RelativeIncrementFallback { EpsilonFloor, SwitchToAbsolute };

    template <
        velocity::VelocitySet     VS,
        NormKind                  NK   = NormKind::L2,
        ConvergenceMode           Mode = ConvergenceMode::Relative,
        RelativeIncrementMode     RIM  = RelativeIncrementMode::FieldDifference,
        RelativeIncrementFallback RIF  = RelativeIncrementFallback::EpsilonFloor
    >
    class VelocityNorm {
        public:
            VelocityNorm(Real tol_) noexcept :
                tol{tol_} {}

            [[nodiscard]] bool isConverged(
                const grid::PopulationsBuffer<VS::Q>& g,
                IterIndex current_iteration
            ) const noexcept {
                /*TODO*/
            }

        private:
            static constexpr Real EPS{1e-14};
            Real tol;
            bool has_previous{false};
            std::vector<Field<VS::D>> previous;

            [[nodiscard]] Real L2NormGrid(const std::vector<Field<VS::D>>& u) const noexcept {
                Real L2_norm = 0;
                for(Index node = 0; node < GridSize(u.size()); ++node)
                    L2_norm += inner(u[node], u[node]);
                return std::sqrt(L2_norm);
            }
    };

} // namespace lbm::convergence