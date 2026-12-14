#pragma once

#include <cstddef>
#include <lbm/types.hpp>

namespace sim::utils {

    template <lbm::Dim D, std::size_t Axis>
    [[nodiscard]] constexpr lbm::Field<D> axisField(lbm::Real value) noexcept {
        lbm::Field<D> u{};
        u[Axis] = value;
        return u;
    }

} // namespace sim::utils