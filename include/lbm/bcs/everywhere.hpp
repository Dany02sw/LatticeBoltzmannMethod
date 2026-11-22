#pragma once

#include <lbm/types.hpp>

namespace lbm::bcs {

    struct Everywhere {
        template <Dim D>
        [[nodiscard]] static constexpr bool operator()(const Coords<D>&) noexcept { return true; }
    };

} // namespace lbm::bcs