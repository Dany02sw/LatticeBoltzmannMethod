#pragma once

#include <array>

#include <lbm/types.hpp>
#include <lbm/velocity/detail/generator_kind.hpp>


namespace lbm::velocity::detail {

    template <typename T>
    inline constexpr bool is_generator_array_v = false;

    template <std::size_t N>
    inline constexpr bool is_generator_array_v<std::array<GeneratorKind, N>> = true;

    template <typename T>
    concept GeneratorArray = is_generator_array_v<T>;


    template <LatticeSize N>
    inline constexpr LatticeSize lattice_size = 2*N + 1;

} // namespace lbm::velocity::detail