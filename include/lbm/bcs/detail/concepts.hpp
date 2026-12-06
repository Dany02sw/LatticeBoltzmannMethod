#pragma once

#include <concepts>

#include <lbm/types.hpp>

namespace lbm::bcs::detail {

    template <typename T>
    concept HasDim = requires {
        { T::D } -> std::convertible_to<Dim>;
    };

} // namespace lbm::bcs::detail