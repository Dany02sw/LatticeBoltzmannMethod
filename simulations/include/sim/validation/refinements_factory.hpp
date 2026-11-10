#pragma once

#include <cstddef>
#include <array>
#include <type_traits>


namespace sim::validation {

    template <std::size_t Nref, typename InitType, typename FactorType>
    [[nodiscard]] auto makeRefinements(InitType initial_value, FactorType refinement_factor) noexcept {
        using ResultType = std::common_type_t<InitType, FactorType>;
        std::array<ResultType, Nref> result;
        result[0] = initial_value;
        for (std::size_t i = 0; i < Nref; ++i)
            result[i] = result[i - 1] * refinement_factor;
        return result;
    }

} // namespace sim::validation