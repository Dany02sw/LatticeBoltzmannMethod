#pragma once

#include <concepts>

#include <sim/validation/descriptors/convergence_kind.hpp>
#include <sim/validation/concepts.hpp>

namespace sim::validation {

    template <typename T>
    concept KindProvider = requires {
        { T::kind } -> std::convertible_to<ConvergenceKind>;
    };


    template <typename T>
    concept ConvergenceTraits =
        RefinementsTraitsProvider<T> &&
        KindProvider<T>; 

        
    template <typename T>
    concept ConvergenceTestTraits =
        RefinementsRangeProvider<T>  &&
        ConvergenceTraits<T>;

} // namespace sim::validation