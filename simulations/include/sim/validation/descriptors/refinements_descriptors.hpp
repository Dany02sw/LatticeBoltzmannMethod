#pragma once

#include <cstddef>

namespace sim::validation {

    template <std::size_t NMin, std::size_t NMax>
    struct RefinementsRange {
        static_assert(NMin < NMax, "RefinementsRange requires NMin (1st template arg) < NMax (2nd template arg)!");
        static constexpr std::size_t n_min = NMin;
        static constexpr std::size_t n_max = NMax;
        static constexpr std::size_t n_ref = NMax - NMin;
    };


    template <auto RefBaseValue, auto RefFactor, auto OtherFixed>
    struct RefinementsTraits {
        static constexpr auto ref_base_value = RefBaseValue;
        static constexpr auto ref_factor     = RefFactor;
        static constexpr auto other_fixed    = OtherFixed;
        using RefType = decltype(RefBaseValue);
    };

} // namespace sim::validation