#pragma once

#include <lbm/types.hpp>
#include <sim/domain/utils/detail/not_excluded_axis.hpp>

namespace sim::domain::utils {

    namespace detail {
    
        template <typename T>
        [[nodiscard]] constexpr T square(T t) noexcept { return t * t; }
    
    } // namespace detail

    template <lbm::Dim D, lbm::DimIndex ExcludedAxis = detail::kNotExcludedAxis>
        requires (D >= 2)
    struct Hypersphere {
        lbm::Coords<D> center;
        lbm::Coord     radius;
        lbm::Coord     radius2 = detail::square(radius);

        [[nodiscard]] constexpr bool operator()(const lbm::Coords<D>& c) const noexcept {
            lbm::Coord sq = 0;
            for (lbm::DimIndex d = 0; d < lbm::DimIndex(D); ++d) {
                if (d != ExcludedAxis) sq += detail::square(c[d] - center[d]);
            }
            return sq <= radius2;
        }
    };

} // namespace sim::domain::utils