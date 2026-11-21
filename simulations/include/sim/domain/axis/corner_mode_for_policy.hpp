#pragma once

#include <lbm/bcs/target_kind.hpp>
#include <sim/domain/axis/all_axes_masks.hpp>

namespace sim::domain::axis {

    template <lbm::bcs::HasTargetKind Policy>
    [[nodiscard]] consteval CornerMode cornerModeFor() noexcept {
        if constexpr (Policy::target_kind_ == lbm::bcs::TargetKind::Translating) return CornerMode::Open;
        else                                                                     return CornerMode::Close;
    }

} // namespace sim::domain::axis