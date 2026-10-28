#pragma once

#include <lbm/types.hpp>

namespace lbm::bcs::detail {

    struct Everywhere {
        template <Dim D>
        [[nodiscard]] static constexpr bool operator()(const Coords<D>&) noexcept { return true; }
    };

} // namespace lbm::bcs::detail