#pragma once

#include <lbm/types.hpp>
#include <lbm/convergence/models/field_convergence.hpp>
#include <lbm/grid/fields/macro_state_buffer.hpp>
#include <lbm/grid/norm/norm_kind.hpp>

namespace lbm::convergence {

    template <Dim D, grid::NormKind NK = grid::NormKind::L2>
    class VelocityConvergence {
        public:
            explicit VelocityConvergence(const grid::MacroStateBuffer<D>& macro, Real tol) noexcept :
                field_convergence_{macro.velocityField(), macro.velocityFieldOld(), tol} {}

            [[nodiscard]] bool isConverged() const noexcept { return field_convergence_.isConverged(); }

        private:
            const FieldConvergence<D, NK> field_convergence_;
    };

} // namespace lbm::convergence