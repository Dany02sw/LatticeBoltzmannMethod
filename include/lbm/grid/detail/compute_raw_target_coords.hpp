#pragma once

#include <lbm/types.hpp>

#include <lbm/velocity/concepts.hpp>
#include <lbm/linalg/operators/elementwise/sum.hpp>

namespace lbm::grid::detail {

    template <velocity::VelocitySet VS>
    [[nodiscard]] constexpr Coords<VS::D> computeRawTargetCoords(const Coords<VS::D>& source_coords, PopIndex q) noexcept {
        using linalg::operator+;
        const Direction<VS::D>& c_q = VS::directions[q];
        return source_coords + c_q;
    }

} // namespace lbm::grid::detail