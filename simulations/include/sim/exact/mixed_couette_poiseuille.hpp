#pragma once

#include <cstddef>

#include <lbm/types.hpp>

#include <sim/exact/couette.hpp>
#include <sim/exact/plane_poiseuille.hpp>
#include <sim/exact/detail/axis_flow_solution.hpp>
#include <sim/utils/axes_checks.hpp>
#include <sim/features/mixed_couette_poiseuille.hpp>


namespace sim::exact {

    template <lbm::Dim D, std::size_t FlowAxis, std::size_t WallAxis>
    class MixedCouettePoiseuilleExactSolution : public detail::AxisFlowSolution<MixedCouettePoiseuilleExactSolution<D, FlowAxis, WallAxis>, D, FlowAxis> {
        public:
            explicit MixedCouettePoiseuilleExactSolution(
                lbm::Real nu, lbm::Real rho_0, lbm::Real channel_amplitude, lbm::Real u_ref, lbm::Real p
            ) noexcept :
                couette_{channel_amplitude, features::couetteVelocity(u_ref, p)},
                poiseuille_{nu, rho_0, channel_amplitude, features::poiseuilleVelocity(u_ref, p)} {
                    static_assert(
                        utils::areDistinctAxes<D, FlowAxis, WallAxis>(),
                        "FlowAxis and WallAxis should be distinct axes in {0, 1, 2}."
                    );
                }

            [[nodiscard]] constexpr lbm::Real flowComponent(const lbm::Coords<D>& c) const noexcept {
                return couette_.flowComponent(c) + poiseuille_.flowComponent(c);
            }

        private:
            CouetteExactSolution<D, FlowAxis, WallAxis> couette_;
            PlanePoiseuilleExactSolution<D, FlowAxis, WallAxis> poiseuille_;

    };

} // namespace sim::exact