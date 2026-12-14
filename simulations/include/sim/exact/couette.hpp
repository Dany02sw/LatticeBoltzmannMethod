#pragma once

#include <cstddef>
#include <lbm/types.hpp>
#include <sim/features/couette.hpp>
#include <sim/exact/detail/axis_flow_solution.hpp>


namespace sim::exact {

    template <lbm::Dim D, std::size_t FlowAxis, std::size_t WallAxis>
    class CouetteExactSolution : public detail::AxisFlowSolution<CouetteExactSolution<D, FlowAxis, WallAxis>, D, FlowAxis> {
        public:
            explicit CouetteExactSolution(lbm::Real channel_amplitude, lbm::Real u_wall) noexcept :
                prefactor_{u_wall / channel_amplitude} {
                    features::assertCouetteDim<D>();
                }

            [[nodiscard]] constexpr lbm::Real flowComponent(const lbm::Coords<D>& c) const noexcept {
                const lbm::Real wall_coord = lbm::Real(c[WallAxis]);
                return prefactor_ * (wall_coord + lbm::Real(0.5));
            } 

        private:
            lbm::Real prefactor_;
            
    };

} // namespace sim::exact