#pragma once

#include <lbm/types.hpp>

#include <sim/steady_state_run_settings.hpp>
#include <sim/domain/channel/poiseuille.hpp>
#include <sim/validation/sweep.hpp>
#include <sim/validation/refinements_descriptors.hpp>
#include <sim/validation/run_monophase_instance.hpp>
#include <sim/validation/refinements_max_it_factories.hpp>


namespace sim::cases {

    template <lbm::Dim D>
    struct Physics {
        lbm::Real     Re    = lbm::Real(6.4);
        lbm::Real     rho_0 = lbm::Real(1);
        lbm::Field<D> u_0{};
    };

    
    template <typename T>
    class PoiseuilleRefinementStep {
        public:
            explicit PoiseuilleRefinementStep(lbm::Real nu, SteadyStateRunSettings settings) noexcept :
                settings_{settings} {}

            void operator()(T ref) noexcept {
                const lbm::Iteration max_it = validation::gridConvergenceMaxIt(settings_.max_it_base, ref, ref_base_value_);
            }


        private:
            lbm::Real nu_;
            SteadyStateRunSettings settings_;
            T ref_base_value_;
            T ref_factor_;
    };

} // namespace sim::cases