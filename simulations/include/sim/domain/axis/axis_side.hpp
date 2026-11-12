#pragma once

#include <lbm/types.hpp>
#include <sim/domain/axis/all_axes_masks.hpp>
#include <sim/domain/axis/axis_masks.hpp>

namespace sim::domain::axis {
    
    enum class AxisSide { Plus, Minus };

    [[nodiscard]] consteval AxisSide opposite(AxisSide side) noexcept {
        return side == AxisSide::Plus ? AxisSide::Minus : AxisSide::Plus;
    }

    template <AxisSide Side, lbm::Dim D, AxisMaskPredicate FPlus, AxisMaskPredicate FMinus>
    [[nodiscard]] constexpr auto makeSideOwns(const AllAxesMasks<D, FPlus, FMinus>& masks, lbm::DimIndex axis) noexcept {
        if constexpr (Side == AxisSide::Plus) return masks.plus(axis);
        else                                  return masks.minus(axis);
    }

} // namespace sim::domain::axis