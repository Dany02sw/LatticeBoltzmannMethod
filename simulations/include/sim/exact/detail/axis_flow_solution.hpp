#pragma once

#include <cstddef>
#include <lbm/types.hpp>
#include <sim/utils/axis_field.hpp>

namespace sim::exact::detail {

    template <typename Derived, lbm::Dim D, std::size_t FlowAxis>
    struct AxisFlowSolution {
        [[nodiscard]] constexpr lbm::Field<D> operator()(const lbm::Coords<D>& c) const noexcept {
            return utils::axisField<D, FlowAxis>(static_cast<const Derived&>(*this).flowComponent(c));
        }
    };

} // namespace sim::exact::detail