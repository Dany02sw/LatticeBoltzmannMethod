#pragma once

#include <algorithm>
#include <limits>
#include <string_view>

#include <lbm/types.hpp>
#include <lbm/grid/postprocess/norm.hpp>
#include <lbm/grid/postprocess/errors.hpp>
#include <lbm/grid/postprocess/norm_kind.hpp>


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
                current_error_ = computeCurrentError();
                return current_error_ < tol_;
            }

            [[nodiscard]] Real currentError() const noexcept { return current_error_; }

            [[nodiscard]] static constexpr std::string_view name() noexcept {
                return grid::gridNormName<NK>();
            }


        private:
            static constexpr Real EPS = Real(1e-14);

            const GridBuffer<Field<D>>& grid_field_new_;
            const GridBuffer<Field<D>>& grid_field_old_;
            const Real tol_;
            mutable Real current_error_ = std::numeric_limits<Real>::max();

            [[nodiscard]] Real computeCurrentError() const noexcept {
                const Real err = grid::gridError<NK>(grid_field_new_, grid_field_old_);
                const Real den = std::max(EPS, grid::gridNorm<NK>(grid_field_new_));
                return err / den;
            }
            
    };

} // namespace lbm::convergence