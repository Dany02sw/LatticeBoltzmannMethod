#pragma once

#include <cstddef>

namespace sim::cases::detail {

    template <std::size_t WallAxisIdx>
    [[nodiscard]] consteval std::size_t resolveFlowAxis() noexcept {
        return (WallAxisIdx == 0) ? 1 : 0;
    }

} // namespace sim::cases::detail