#pragma once

#include <concepts>
#include <type_traits>
#include <cstddef>

#include <lbm/types.hpp>
#include <lbm/postprocess/errors/errors.hpp>


namespace sim::validation {

    template <typename StepFn, typename RefType>
    concept RefinementStep =
        std::invocable<StepFn, RefType> &&
        std::same_as<std::invoke_result_t<StepFn, RefType>, lbm::postprocess::Errors>;


    template <typename RefTransformFn, typename RefType, typename ResultType = lbm::Real>
    concept RefinementMapping =
        std::regular_invocable<RefTransformFn, RefType> &&
        std::convertible_to<std::invoke_result_t<RefTransformFn, RefType>, ResultType>;

        
    template <typename T>
    concept RefinementsRangeProvider = requires {
        { T::n_min } -> std::convertible_to<std::size_t>;
        { T::n_max } -> std::convertible_to<std::size_t>;
        { T::n_ref } -> std::convertible_to<std::size_t>;
    };

    template <typename T>
    concept RefinementsTraitsProvider = requires {
        T::ref_base_value;
        T::ref_factor;
        T::other_fixed;
        typename T::RefType;
    };

} // namespace sim::validation