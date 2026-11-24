#pragma once

#include <cstddef>
#include <array>
#include <type_traits>


namespace sim::validation {

    template <std::size_t Nref, typename InitType, typename FactorType>
    [[nodiscard]] constexpr auto makeRefinements(InitType initial_value, FactorType refinement_factor) noexcept {
        static_assert(Nref > 0, "The number of refinements must be > 0!");
        using ResultType = std::common_type_t<InitType, FactorType>;
        std::array<ResultType, Nref> result;
        result[0] = initial_value;
        for (std::size_t i = 1; i < Nref; ++i)
            result[i] = result[i - 1] * refinement_factor;
        return result;
    }

} // namespace sim::validation