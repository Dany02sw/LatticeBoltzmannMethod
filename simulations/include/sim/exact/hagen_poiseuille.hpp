#pragma once

#include <cstddef>

#include <lbm/types.hpp>

#include <sim/features/poiseuille.hpp>
#include <sim/utils/resolve_axis.hpp>
#include <sim/utils/cross_section_center.hpp>

namespace sim::exact {

    template <std::size_t FlowAxis>
    class HagenPoiseuilleExactSolution {
        static_assert(FlowAxis < 3, "FlowAxis cannot exceed physical dimension");
        public:
            explicit constexpr HagenPoiseuilleExactSolution(
                lbm::Real nu, lbm::Real rho_0, lbm::Coord radius, lbm::Real max_u
            ) noexcept :
                prefactor_{features::poiseuilleExactPrefactor<kind_>(nu, rho_0, lbm::Real(2 * radius), max_u)},
                radius_sq_{lbm::Real(radius * radius)},
                center_{utils::crossSectionCenter<3, FlowAxis>(radius)} {}

            [[nodiscard]] constexpr lbm::Field<3> operator()(const lbm::Coords<3>& coords) const noexcept {
                const lbm::Real d1 = lbm::Real(coords[wall_axis_1_] - center_[wall_axis_1_]);
                const lbm::Real d2 = lbm::Real(coords[wall_axis_2_] - center_[wall_axis_2_]);
                lbm::Field<3> u{};
                u[FlowAxis] = prefactor_ * (radius_sq_ - (d1 * d1 + d2 * d2));
                return u;
            }
            

        private:
            static constexpr std::size_t wall_axis_1_ = utils::resolveAxis<FlowAxis>();
            static constexpr std::size_t wall_axis_2_ = utils::resolveOtherAxis3D<FlowAxis, wall_axis_1_>();
            lbm::Real prefactor_;
            lbm::Real radius_sq_;
            lbm::Coords<3> center_;
            inline static constexpr features::PoiseuilleKind kind_ = features::PoiseuilleKind::Hagen;
            
    };

} // namespace sim::exact
