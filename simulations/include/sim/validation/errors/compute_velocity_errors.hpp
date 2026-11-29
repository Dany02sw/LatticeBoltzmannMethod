#pragma once

#include <utility>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/bcs/concepts.hpp>
#include <lbm/domain/domain.hpp>

#include <sim/validation/errors/field_validation.hpp>
#include <sim/validation/errors/compute_validation_errors.hpp>


namespace sim::validation {

    template <
        lbm::velocity::VelocitySet VS, lbm::grid::Layout<VS::D> L, lbm::bcs::DynamicBC DynBCs,
        lbm::grid::GridVectorField<VS::D> UEx
    >
    [[nodiscard]] auto computeVelocityErrors(
        const lbm::domain::Domain<VS, L, DynBCs>& domain, UEx&& u_ex_fn, lbm::Real error_weight
    ) {
        return computeValidationErrors<VS::D>(
            domain.layout(), FieldValidation{domain.macroState().velocityField(), std::forward<UEx>(u_ex_fn)}, error_weight
        );
    }

} // namespace sim::validation