#pragma once

#include <cstddef>

#include <lbm/types.hpp>

#include <sim/features/poiseuille.hpp>


namespace sim::exact {

    template <lbm::Dim D, std::size_t FlowAxis, std::size_t WallAxis1, std::size_t WallAxis2>
    class HagenPoiseuilleExactSolution {
        public:
            explicit constexpr HagenPoiseuilleExactSolution(
                lbm::Real nu, lbm::Real rho_0, lbm::Real channel_amplitude, lbm::Real max_u,
                lbm::PhysCoords<2> center
            ) noexcept :
                prefactor_{features::poiseuilleExactPrefactor<kind_>(nu, rho_0, channel_amplitude, max_u)},
                radius_sq_{(channel_amplitude * lbm::Real(0.5)) * (channel_amplitude * lbm::Real(0.5))},
                center_{center} {
                    features::assertHagenPoiseuilleDim<D>();
                }

            [[nodiscard]] constexpr lbm::Field<D> operator()(const lbm::Coords<D>& coords) const noexcept {
                const lbm::Real d1 = coords[WallAxis1] - center_[0];
                const lbm::Real d2 = coords[WallAxis2] - center_[1];
                lbm::Field<D> u{};
                u[FlowAxis] = prefactor_ * (radius_sq_ - (d1 * d1 + d2 * d2));
                return u;
            }
            

        private:
            lbm::Real prefactor_;
            lbm::Real radius_sq_;
            lbm::PhysCoords<2> center_;
            inline static constexpr features::PoiseuilleKind kind_ = features::PoiseuilleKind::Hagen; 
            
    };

} // namespace sim::exact
