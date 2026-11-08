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

        
    template <typename RefTransformFn, typename RefType>
    concept RefinementTransform =
        std::regular_invocable<RefTransformFn, RefType> &&
        std::convertible_to<std::invoke_result_t<RefTransformFn, RefType>, lbm::Real>;

} // namespace sim::validation