#pragma once

#include <array>
#include <cstddef>

#include <lbm/types.hpp>
#include <lbm/postprocess/errors/error_series.hpp>
#include <lbm/postprocess/errors/errors.hpp>

#include <sim/validation/harness.hpp>
#include <sim/validation/concepts.hpp>

namespace sim::validation {

    template <
        typename RefType, std::size_t Nref,
        RefinementStep<RefType> StepFn,
        RefinementTransform<RefType> RefTransformFn
    >
    [[nodiscard]] lbm::postprocess::ErrorSeries<Nref> sweep(
        const std::array<RefType, Nref>& refinements,
        StepFn&& refinement_step,
        RefTransformFn&& ref_to_x_ref
    ) {
        lbm::postprocess::ErrorSeries<Nref> error_series;
        for (std::size_t i = 0; i < Nref; ++i) {
            const lbm::postprocess::Errors step_errors = refinement_step(refinements[i]);
            const lbm::Real x_ref = ref_to_x_ref(refinements[i]);
            error_series.record(i, step_errors, x_ref);
        }
        return error_series;
    }

} // namespace sim::validation