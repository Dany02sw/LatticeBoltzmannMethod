#pragma once

#include <lbm/types.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/grid/utils/eval_on_grid.hpp>
#include <lbm/postprocess/errors/errors.hpp>
#include <lbm/postprocess/errors/grid_errors.hpp>

#include <sim/validation/errors/field_validation.hpp>

namespace sim::validation::detail {

    template <lbm::Dim D, lbm::grid::Layout<D> L, typename T, lbm::grid::GridField<T, D> ExactFn>
    [[nodiscard]] lbm::postprocess::Errors computeFieldErrors(
        const L& layout, const lbm::GridBuffer<lbm::Index>& fluid_nodes,
        const FieldValidation<T, ExactFn>& field, lbm::Real error_weight
    ) {
        const lbm::GridBuffer<T> ex_grid = lbm::grid::evalOnGrid<D, T>(layout, field.exact_fn);    
        return lbm::postprocess::gridErrors(field.computed, ex_grid, fluid_nodes, error_weight);
    }

} // namespace sim::validation::detail