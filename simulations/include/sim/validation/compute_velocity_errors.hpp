#pragma once

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/grid/utils/eval_on_grid.hpp>
#include <lbm/bcs/concepts.hpp>
#include <lbm/postprocess/errors/errors.hpp>
#include <lbm/postprocess/errors/grid_errors.hpp>
#include <lbm/domain/domain.hpp>


namespace sim::validation {

    template <
        lbm::velocity::VelocitySet                     VS,
        lbm::grid::Layout<VS::D>                       L,
        lbm::bcs::DynamicBC                            DynBCs,
        lbm::grid::GridVectorField<VS::D>              UEx
    >
    [[nodiscard]] lbm::postprocess::Errors computeVelocityErrors(
        const lbm::domain::Domain<VS, L, DynBCs>& domain,
        UEx&& u_ex_fn, lbm::Real error_weight
    ) {
        const lbm::GridBuffer<lbm::Field<VS::D>> u_ex_grid = lbm::grid::evalOnGrid<VS::D, lbm::Field<VS::D>>(domain.layout(), u_ex_fn);        
        return lbm::postprocess::gridErrors(domain.macroState().velocityField(), u_ex_grid, error_weight);
    }

} // namespace sim::validation