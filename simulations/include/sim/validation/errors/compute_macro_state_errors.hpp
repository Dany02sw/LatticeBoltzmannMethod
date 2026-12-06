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
#include <sim/exact/utils/wrap_exact_field.hpp>


namespace sim::validation {

    template <typename Self>
    class ComputeMacroStateErrors {
        public:
            explicit ComputeMacroStateErrors(Self self, lbm::Iteration it, lbm::Real error_weight) noexcept :
                self_{std::move(self)}, it_{it}, error_weight_{error_weight} {}

            template <lbm::velocity::VelocitySet VS, lbm::grid::Layout<VS::D> L, lbm::bcs::DynamicBC DynBCs>
                requires exact::MacroStateExact<Self, VS::D>
            [[nodiscard]] auto operator()(const lbm::domain::Domain<VS, L, DynBCs>& domain) const {
                return computeValidationErrors<VS::D>(
                    domain.layout(), domain.topology().fluid_nodes, error_weight_,
                    FieldValidation{
                        domain.macroState().velocityField(),
                        exact::wrapExactField<VS::D, exact::ExactField::Velocity>(self_, it_),
                        io::velocity_field_name
                    },
                    FieldValidation{
                        domain.macroState().densityField(), 
                        exact::wrapExactField<VS::D, exact::ExactField::Density>(self_, it_),
                        io::density_field_name
                    }
                );
            }
                
        private:
            Self self_;
            lbm::Iteration it_;
            lbm::Real error_weight_;
    };

} // namespace sim::validation