#pragma once

#include <cstddef>
#include <lbm/types.hpp>
#include <sim/features/poiseuille.hpp>
#include <sim/exact/detail/axis_flow_solution.hpp>


namespace sim::exact {

    template <lbm::Dim D, std::size_t FlowAxis, std::size_t WallAxis>
    class PlanePoiseuilleExactSolution : public detail::AxisFlowSolution<PlanePoiseuilleExactSolution<D, FlowAxis, WallAxis>, D, FlowAxis> {
        public:
            explicit constexpr PlanePoiseuilleExactSolution(lbm::Real nu, lbm::Real rho_0, lbm::Real channel_amplitude, lbm::Real max_u) noexcept :
                prefactor_{features::poiseuilleExactPrefactor<kind_>(nu, rho_0, channel_amplitude, max_u)},
                wall_bound_{channel_amplitude - lbm::Real(0.5)} {
                    features::assertPlanePoiseuilleDim<D>();
                }

            [[nodiscard]] constexpr lbm::Real flowComponent(const lbm::Coords<D>& c) const noexcept {
                const lbm::Real wall_coord = lbm::Real(c[WallAxis]);
                return prefactor_ * (wall_coord + lbm::Real(0.5)) * (wall_bound_ - wall_coord);
            }


        private:
            lbm::Real prefactor_;
            lbm::Real wall_bound_;
            static constexpr features::PoiseuilleKind kind_ = features::PoiseuilleKind::Plane; 

    };

} // namespace sim::exact