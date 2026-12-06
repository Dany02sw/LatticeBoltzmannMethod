#pragma once

#include <limits>
#include <lbm/types.hpp>

namespace lbm::grid {

    template <Dim D>
    class MacroStateBuffer {
        public:
            explicit MacroStateBuffer(GridVolume grid_volume) :
                rho_grid_(grid_volume, std::numeric_limits<Real>::quiet_NaN()) {
                    Field<D> nan_field;
                    nan_field.fill(std::numeric_limits<Real>::quiet_NaN());
                    u_grid_.resize(grid_volume, nan_field);
                    u_grid_old_.resize(grid_volume, nan_field);
                }

            void initialize(Index node_idx, Real rho_0, const Field<D>& u_0) noexcept {
                storeMacroState(node_idx, rho_0, u_0);
                u_grid_old_[node_idx] = u_0;
            }

            void storeMacroState(Index node_idx, Real rho_node, const Field<D>& u_node) noexcept {
                rho_grid_[node_idx] = rho_node;
                u_grid_[node_idx]   = u_node;
            }

            [[nodiscard]] const GridBuffer<Real>&     densityField()     const noexcept { return rho_grid_;   }
            [[nodiscard]] const GridBuffer<Field<D>>& velocityField()    const noexcept { return u_grid_;     }
            [[nodiscard]] const GridBuffer<Field<D>>& velocityFieldOld() const noexcept { return u_grid_old_; }

            [[nodiscard]] Real densityField(Index node_idx) const noexcept { return rho_grid_[node_idx]; }

            void swapVelocityBuffers() noexcept { std::swap(u_grid_, u_grid_old_); }

            
        private:
            GridBuffer<Real>     rho_grid_;
            GridBuffer<Field<D>> u_grid_;
            GridBuffer<Field<D>> u_grid_old_;

    };

} // namespace lbm::grid