#pragma once

#include <utility>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/bcs/concepts.hpp>
#include <lbm/domain/domain.hpp>

#include <sim/io/field_names.hpp>
#include <sim/validation/errors/field_validation.hpp>
#include <sim/validation/errors/compute_validation_errors.hpp>


namespace sim::validation {

    template <typename RhoEx, typename UEx>
    class ComputeMacroStateErrors {
        public:
            explicit ComputeMacroStateErrors(RhoEx rho_ex_fn, UEx u_ex_fn, lbm::Real error_weight) noexcept :
                rho_ex_fn_{std::move(rho_ex_fn)}, u_ex_fn_{std::move(u_ex_fn)}, error_weight_{error_weight} {}

            template <lbm::velocity::VelocitySet VS, lbm::grid::Layout<VS::D> L, lbm::bcs::DynamicBC DynBCs>
                requires lbm::grid::GridScalarField<RhoEx, VS::D> && lbm::grid::GridVectorField<UEx, VS::D>
            [[nodiscard]] auto operator()(const lbm::domain::Domain<VS, L, DynBCs>& domain) const {
                return computeValidationErrors<VS::D>(
                    domain.layout(), error_weight_,
                    FieldValidation{domain.macroState().velocityField(), u_ex_fn_,   io::velocity_field_name},
                    FieldValidation{domain.macroState().densityField(),  rho_ex_fn_, io::density_field_name}
                );
            }
                
        private:
            RhoEx rho_ex_fn_;
            UEx u_ex_fn_;
            lbm::Real error_weight_;
    };

} // namespace sim::validation