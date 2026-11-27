#pragma once

#include <tbx/linalg/operators/elementwise/sum.hpp>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>

namespace lbm::grid::detail {

    template <velocity::VelocitySet VS>
    [[nodiscard]] constexpr Coords<VS::D> computeRawTargetCoords(const Coords<VS::D>& source_coords, PopIndex q) noexcept {
        using tbx::linalg::operator+;
        const Direction<VS::D>& c_q = VS::c[q];
        return source_coords + c_q;
    }

} // namespace lbm::grid::detail