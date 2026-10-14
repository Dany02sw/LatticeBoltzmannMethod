#pragma once 

#include <algorithm>

#include <lbm/types.hpp>
#include <lbm/grid/concepts.hpp>

namespace lbm::grid::detail {

    template<Grid G>
    [[nodiscard]] constexpr GridVolume computeInnerNodes(const G &g, const Coords<G::D>& sizes) noexcept {
        GridVolume inner_size = GridVolume(1);
        for (Dim d = 0; d < G::D; ++d)
            inner_size *= std::max<GridVolume>(0, sizes[d]);
        return inner_size;
    }

} // namespace lbm::grid::detail