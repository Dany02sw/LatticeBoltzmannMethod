#pragma once

#include <concepts>
#include <lbm/types.hpp>

namespace lbm::grid {

    template <typename L, Dim D>
    concept Layout = requires(L& l, const Coords<D>& coords, Index idx) {
        { l.nodeIndex(coords) } -> std::same_as<Index>;
        { l.idxToCoords(idx)  } -> std::same_as<Coords<D>>;
        { l.sizes()           } -> std::same_as<const Coords<D>&>;
        { l.gridVolume()      } -> std::same_as<GridVolume>;
    };    

} // namespace lbm::grid