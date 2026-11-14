#pragma once

#include <lbm/types.hpp>

#include <sim/steady_state_run_settings.hpp>
#include <sim/domain/channel/poiseuille.hpp>
#include <sim/validation/sweep.hpp>
#include <sim/validation/refinements_descriptors.hpp>
#include <sim/validation/run_monophase_instance.hpp>
#include <sim/validation/max_it_policies.hpp>


namespace sim::cases {

    template <typename RefType>
    class PoiseuilleRefinementStep {
        public:
            explicit PoiseuilleRefinementStep(lbm::Real nu, SteadyStateRunSettings settings) noexcept :
                settings_{settings} {}

            void operator()(RefType ref) noexcept {
            }


        private:
            lbm::Real nu_;
            SteadyStateRunSettings settings_;
            RefType ref_base_value_;
            RefType ref_factor_;
    };

} // namespace sim::cases