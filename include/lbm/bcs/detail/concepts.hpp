#pragma once

#include <concepts>

#include <lbm/types.hpp>

namespace lbm::bcs::detail {

    template <typename M, Dim D>
    concept MaskPredicate = requires(M m, const Coords<D>& coords) {
        { m(coords) } -> std::same_as<bool>;
    };

} // namespace lbm::bcs::detail