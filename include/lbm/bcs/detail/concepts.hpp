#pragma once

#include <concepts>

#include <lbm/types.hpp>

namespace lbm::bcs::detail {

    template <typename M, Dim D>
    concept MaskPredicate = requires(M m, const Coords<D>& coords) {
        { m(coords) } -> std::same_as<bool>;
    };


    template <typename T>
    concept HasDim = requires {
        { T::D } -> std::convertible_to<Dim>;
    };

} // namespace lbm::bcs::detail