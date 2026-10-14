#pragma once

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/equilibrium/detail/equilibrium_constants.hpp>
#include <lbm/equilibrium/detail/equilibrium_input.hpp>


namespace lbm::equilibrium {
    
    template <velocity::VelocitySet VS>
    class IncompressiblePolicy {
        public:
            explicit IncompressiblePolicy(Real rho_0) noexcept :
                rho_0_{rho_0} {}

            [[nodiscard]] Real operator()(detail::NodalInput common, detail::PopulationInput loop) const noexcept {
                return loop.w * (
                    common.rho + 
                    rho_0_ * (
                        (k::one_over_cs2 * loop.cu)
                        + (k::one_over_two_times_cs4 * loop.cu * loop.cu)
                        - (k::one_over_two_times_cs2 * common.u2)
                    )
                );
            }
        
        private:
            using k = detail::EquilibriumConstants<VS>;
            const Real rho_0_;
    };

} // namespace lbm::equilibrium