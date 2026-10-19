#pragma once

#include <concepts>
#include <type_traits>
#include <lbm/types.hpp>

namespace lbm::grid {

    template <typename L, Dim D>
    concept Layout = requires(L& l, const Coords<D>& coords, Index idx) {
        { l.nodeIndex(coords) } -> std::same_as<Index>;
        { l.idxToCoords(idx)  } -> std::same_as<Coords<D>>;
        { l.sizes()           } -> std::same_as<const Coords<D>&>;
        { l.gridVolume()      } -> std::same_as<GridVolume>;
    };


    template <typename F, typename T, Dim D>
    concept GridField = std::is_invocable_r_v<T, F, const Coords<D>&>;

    template <typename F, Dim D>
    concept GridScalarField = GridField<F, Real, D>;

    template <typename F, Dim D>
    concept GridVectorField = GridField<F, Field<D>, D>;

} // namespace lbm::grid