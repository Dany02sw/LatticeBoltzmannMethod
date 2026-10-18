#pragma once

#include <algorithm>

#include <lbm/types.hpp>
#include <lbm/grid/norm/norm.hpp>
#include <lbm/grid/norm/norm_kind.hpp>

namespace lbm::convergence {

    template <Dim D, grid::NormKind NK = grid::NormKind::L2>
    class FieldConvergence {
        public:
            FieldConvergence(
                const GridBuffer<Field<D>>& grid_field_new,
                const GridBuffer<Field<D>>& grid_field_old,
                Real tol
            ) noexcept :
                grid_field_new_{grid_field_new},
                grid_field_old_{grid_field_old},
                tol_{tol} {}


            [[nodiscard]] bool isConverged() const noexcept {
                const Real err = grid::gridError<NK>(grid_field_new_, grid_field_old_);
                const Real den = std::max(EPS, grid::gridNorm<NK>(grid_field_new_));
                return (err / den) < tol_;
            }

        private:
            static constexpr Real EPS = Real(1e-14);

            const GridBuffer<Field<D>>& grid_field_new_;
            const GridBuffer<Field<D>>& grid_field_old_;
            const Real tol_;
            
    };

} // namespace lbm::convergence