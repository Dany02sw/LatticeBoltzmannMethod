#pragma once

#include <array>
#include <cstddef>
#include <tuple>
#include <type_traits>

#include <lbm/types.hpp>

#include <sim/validation/concepts.hpp>
#include <sim/validation/errors/named_error_series.hpp>

namespace sim::validation {

    template <
        typename RefType, std::size_t Nref,
        RefinementStep<RefType> StepFn,
        RefinementMapping<RefType> RefTransformFn
    >
    [[nodiscard]] auto sweep(
        const std::array<RefType, Nref>& refinements,
        StepFn&& refinement_step,
        RefTransformFn&& ref_to_x_ref
    ) {
        constexpr std::size_t n_fields = std::tuple_size_v<std::invoke_result_t<StepFn&, RefType>>;
        std::array<NamedErrorSeries<Nref>, n_fields> result{};
        for (std::size_t i = 0; i < Nref; ++i) {
            const auto step_errors = refinement_step(refinements[i]);
            const lbm::Real x_ref  = ref_to_x_ref(refinements[i]);
            for (std::size_t field_idx = 0; field_idx < n_fields; ++field_idx) {
                result[field_idx].name = step_errors[field_idx].name;
                result[field_idx].series.record(i, step_errors[field_idx].errors, x_ref);
            }
        }
        return result;
    }

} // namespace sim::validation