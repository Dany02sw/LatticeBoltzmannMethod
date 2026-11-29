#pragma once

#include <array>

#include <lbm/types.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/postprocess/errors/errors.hpp>

#include <sim/validation/errors/field_validation.hpp>
#include <sim/validation/errors/detail/compute_field_errors.hpp>


namespace sim::validation {

    template <lbm::Dim D, lbm::grid::Layout<D> L, typename... Ts, lbm::grid::GridField<Ts, D>... ExactFns>
    [[nodiscard]] std::array<lbm::postprocess::Errors, sizeof...(Ts)> computeValidationErrors(
        const L& layout, const FieldValidation<Ts, ExactFns>&... fields, lbm::Real error_weight
    ) noexcept {
        return { detail::computeFieldErrors<D>(layout, fields, error_weight)... };
    }

} // namespace sim::validation