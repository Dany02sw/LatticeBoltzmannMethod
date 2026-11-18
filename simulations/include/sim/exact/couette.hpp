#pragma once

#include <cstddef>
#include <lbm/types.hpp>
#include <sim/features/couette.hpp>

namespace sim::exact {

    template <lbm::Dim D, std::size_t FlowAxis, std::size_t WallAxis>
    class CouetteExactSolution {
        public:
            explicit CouetteExactSolution(lbm::Real channel_amplitude, lbm::Real u_wall) noexcept :
                prefactor_{u_wall / channel_amplitude} {
                    features::assertCouetteDim<D>();
                }

            [[nodiscard]] constexpr lbm::Field<D> operator()(const lbm::Coords<D>& coords) const noexcept {
                const lbm::Real wall_coord = lbm::Real(coords[WallAxis]);
                lbm::Field<D> u{};
                u[FlowAxis] = prefactor_ * (wall_coord + lbm::Real(0.5));
                return u;
            }

        private:
            lbm::Real prefactor_;
            
    };

} // namespace sim::exact