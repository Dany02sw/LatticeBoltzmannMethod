#pragma once

#include <cstddef>
#include <array>

#include <lbm/types.hpp>

#include <sim/features/duct.hpp>
#include <sim/utils/axes_checks.hpp>
#include <sim/utils/resolve_axis.hpp>
#include <sim/exact/detail/axis_flow_solution.hpp>


namespace sim::exact {

    template <std::size_t FlowAxis, std::size_t CoshAxis, std::size_t NTerms>
    class DuctExactSolution : public detail::AxisFlowSolution<DuctExactSolution<FlowAxis, CoshAxis, NTerms>, 3, FlowAxis> {
        public:
            explicit DuctExactSolution(lbm::Real b, lbm::Real c, lbm::Real max_u) noexcept :
                half_cosh_size_{c}, half_cos_size_{b},
                terms_{features::ductSeriesTerms<NTerms>(b, c)},
                prefactor_{features::ductExactPrefactor<NTerms>(terms_, max_u)} {
                    static_assert(
                        utils::areDistinctAxes<3, FlowAxis, CoshAxis>(),
                        "FlowAxis and CoshAxis must be distinct indices in {0, 1, 2}"
                    );
                }

            [[nodiscard]] lbm::Real flowComponent(const lbm::Coords<3>& c) const noexcept {
                constexpr lbm::Real one_half = lbm::Real(0.5);
                const lbm::Real cosh_coord   = lbm::Real(c[CoshAxis])  + one_half - half_cosh_size_;
                const lbm::Real cos_coord    = lbm::Real(c[cos_axis_]) + one_half - half_cos_size_;
                return prefactor_ * features::evaluateDuctSeries(terms_, cos_coord, cosh_coord);
            }


        private:
            static constexpr std::size_t cos_axis_ = utils::resolveOtherAxis3D<FlowAxis, CoshAxis>();
            lbm::Real half_cosh_size_;
            lbm::Real half_cos_size_;
            std::array<features::DuctSeriesTerm, NTerms> terms_;
            lbm::Real prefactor_;

    };

} // namespace sim::exact