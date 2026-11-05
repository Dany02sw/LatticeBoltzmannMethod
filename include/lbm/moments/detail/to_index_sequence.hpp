#pragma once

#include <cstddef>
#include <utility>

namespace lbm::moments::detail {

    template <auto Arr, std::size_t... Is>
    [[nodiscard]] consteval auto arrayToIndexSequence(std::index_sequence<Is...>) noexcept {
        return std::index_sequence<Arr[Is]...>{};
    }

    template <auto Arr>
    [[nodiscard]] consteval auto toIndexSequence() noexcept {
        return arrayToIndexSequence<Arr>(std::make_index_sequence<Arr.size()>{});
    }

} // namespace lbm::moments::detail