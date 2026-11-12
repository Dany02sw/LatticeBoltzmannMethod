#pragma once

#include <cstddef>

#include <lbm/types.hpp>

#include <sim/features/poiseuille.hpp>


namespace sim::exact {

    template <lbm::Dim D, std::size_t FlowAxis, std::size_t WallAxis>
    class PlanePoiseuilleExactSolution {
        public:
            constexpr PlanePoiseuilleExactSolution(lbm::Real nu, lbm::Real rho_0, lbm::Real channel_amplitude, lbm::Real body_force) noexcept :
                prefactor_{body_force / (lbm::Real(2) * rho_0 * nu)},
                wall_bound_{channel_amplitude - lbm::Real(0.5)} {
                    features::assertPlanePoiseuilleDim<D>();
                }

            [[nodiscard]] constexpr lbm::Field<D> operator()(const lbm::Coords<D>& coords) const noexcept {
                const lbm::Real wall_coord = coords[WallAxis];
                lbm::Field<D> u{};
                u[FlowAxis] = prefactor_ * (wall_coord + lbm::Real(0.5)) * (wall_bound_ - wall_coord);
                return u;
            }

        private:
            lbm::Real prefactor_;
            lbm::Real wall_bound_;
    };

} // namespace sim::exact