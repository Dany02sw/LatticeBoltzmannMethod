#pragma once

#include <concepts>
#include <type_traits>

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
    concept RefBaseValueProvider = requires {
        T::ref_base_value;
        typename T::RefType;
    };

} // namespace sim::validation