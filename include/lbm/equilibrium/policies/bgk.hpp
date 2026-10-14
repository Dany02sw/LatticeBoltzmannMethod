#pragma once

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/velocity/hermite_constants.hpp>
#include <lbm/equilibrium/detail/equilibrium_input.hpp>

namespace lbm::equilibrium {
    
    template <velocity::VelocitySet VS>
    class BGKPolicy {
        public:
            [[nodiscard]] Real operator()(detail::NodalInput nodal, detail::PopulationInput population) const noexcept {
                return population.w * nodal.rho * (
                        k::one
                        + (k::one_over_cs2 * population.cu)
                        + (k::one_over_two_times_cs4 * population.cu * population.cu)
                        - (k::one_over_two_times_cs2 * nodal.u2)
                    );
            }

        private:
            using k = velocity::HermiteConstants<VS>;

    };

} // namespace lbm::equilibrium