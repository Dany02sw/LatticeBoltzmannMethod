#pragma once

#include <array>

#include <lbm/types.hpp>
#include <lbm/grid/concepts.hpp>

#include <sim/validation/errors/field_validation.hpp>
#include <sim/validation/errors/detail/compute_field_errors.hpp>
#include <sim/validation/errors/named_errors.hpp>


namespace sim::validation {

    template <lbm::Dim D, lbm::grid::Layout<D> L, typename... Ts, lbm::grid::GridField<Ts, D>... ExactFns>
    [[nodiscard]] std::array<NamedErrors, sizeof...(Ts)> computeValidationErrors(
        const L& layout, const lbm::GridBuffer<lbm::Index>& fluid_nodes, lbm::Real error_weight,
        const FieldValidation<Ts, ExactFns>&... fields
    ) noexcept {
        return { NamedErrors{fields.name, detail::computeFieldErrors<D>(layout, fluid_nodes, fields, error_weight)}... };
    }

} // namespace sim::validation