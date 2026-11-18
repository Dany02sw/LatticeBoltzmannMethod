#pragma once

#include <lbm/types.hpp>

namespace sim::features {

    template <lbm::Dim D>
    consteval void assertCouetteDim() noexcept {
        static_assert(D >= 2, "Couette flow problem is only valid for D >= 2!");
    }

} // namespace sim::features