#pragma once

#include <string_view>

#include <lbm/types.hpp>
#include <lbm/convergence/criteria/field_convergence.hpp>
#include <lbm/grid/fields/macro_state_buffer.hpp>
#include <lbm/postprocess/norm/norm_kind.hpp>


namespace lbm::convergence {

    template <Dim D, postprocess::NormKind NK = postprocess::NormKind::L2>
    class VelocityConvergence {
        public:
            explicit VelocityConvergence(
                const grid::MacroStateBuffer<D>& macro, const GridBuffer<Index>& fluid_nodes, Real tol
            ) noexcept :
                field_convergence_{macro.velocityField(), macro.velocityFieldOld(), fluid_nodes, tol} {}

            void computeCurrentError() const noexcept { field_convergence_.computeCurrentError(); }
             
            [[nodiscard]] bool isConverged()  const noexcept { return field_convergence_.isConverged();  }
            [[nodiscard]] Real currentError() const noexcept { return field_convergence_.currentError(); }

            [[nodiscard]] constexpr std::string_view name() const noexcept { return field_convergence_.name(); }

        private:
            const FieldConvergence<D, NK> field_convergence_;
    };

} // namespace lbm::convergence