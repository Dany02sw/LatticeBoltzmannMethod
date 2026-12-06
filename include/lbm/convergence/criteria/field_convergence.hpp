#pragma once

#include <algorithm>
#include <limits>
#include <string_view>

#include <lbm/types.hpp>
#include <lbm/postprocess/norm/grid_norm.hpp>
#include <lbm/postprocess/errors/grid_errors.hpp>
#include <lbm/postprocess/norm/norm_kind.hpp>


namespace lbm::convergence {

    template <Dim D, postprocess::NormKind NK = postprocess::NormKind::L2>
    class FieldConvergence {
        public:
            FieldConvergence(
                const GridBuffer<Field<D>>& grid_field_new, const GridBuffer<Field<D>>& grid_field_old,
                const GridBuffer<Index>& fluid_nodes, Real tol
            ) noexcept :
                grid_field_new_{grid_field_new}, grid_field_old_{grid_field_old},
                fluid_nodes_{fluid_nodes}, tol_{tol} {}


            [[nodiscard]] bool isConverged() const noexcept {
                current_error_ = computeCurrentError();
                return current_error_ < tol_;
            }

            [[nodiscard]] Real currentError() const noexcept { return current_error_; }

            [[nodiscard]] static constexpr std::string_view name() noexcept {
                return postprocess::gridNormName<NK>();
            }


        private:
            static constexpr Real EPS = Real(1e-14);

            const GridBuffer<Field<D>>& grid_field_new_;
            const GridBuffer<Field<D>>& grid_field_old_;
            const GridBuffer<Index>& fluid_nodes_;
            const Real tol_;
            mutable Real current_error_ = std::numeric_limits<Real>::max();

            [[nodiscard]] Real computeCurrentError() const noexcept {
                const Real err = postprocess::gridError<NK>(grid_field_new_, grid_field_old_, fluid_nodes_);
                const Real den = std::max(EPS, postprocess::gridNorm<NK>(grid_field_new_, fluid_nodes_));
                return err / den;
            }
            
    };

} // namespace lbm::convergence