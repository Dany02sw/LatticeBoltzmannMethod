#pragma once

#include <utility>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/postprocess/errors/errors.hpp>

#include <sim/steady_state_run_settings.hpp>
#include <sim/physics.hpp>
#include <sim/lattice_instance_params.hpp>
#include <sim/domain/axis/axis_side.hpp>
#include <sim/domain/utils/hypercube_factory.hpp>
#include <sim/validation/concepts.hpp>
#include <sim/validation/lattice_domain_parameters.hpp>
#include <sim/validation/run_monophase_validated_instance.hpp>
#include <sim/utils/pow.hpp>
#include <sim/cases/concepts.hpp>
#include <sim/cases/detail/resolve_flow_axis.hpp>
#include <sim/cases/detail/resolve_instance_params.hpp>


namespace sim::cases::detail {

    template <
        lbm::velocity::VelocitySet VS,
        validation::RefinementsTraitsProvider Traits,
        validation::RefinementMapping<lbm::Real> NuP,
        validation::RefinementMapping<typename Traits::RefType, lbm::Iteration> MaxItP
    >
    class MonophaseRefinementStep {
        public:
            explicit MonophaseRefinementStep(
                Physics<VS::D> physics, SteadyStateRunSettings settings,
                NuP nu_policy, MaxItP max_it_policy
            ) noexcept :
                physics_{std::move(physics)}, settings_{std::move(settings)},
                nu_policy_{std::move(nu_policy)}, max_it_policy_{std::move(max_it_policy)} {}


            template <MonophaseInstanceObject<VS> WI, typename ExactSolutionFactory>
            [[nodiscard]] lbm::postprocess::Errors operator()(
                Traits::RefType ref, WI with_instance, ExactSolutionFactory&& make_u_ex_fn
            ) {
                const LatticeInstanceParams params = detail::resolveInstanceParams<Traits>(ref, nu_policy_, max_it_policy_);
                return with_instance(
                    physics_, settings_, params,
                    [&] (auto& solver, auto& run_policy) {
                        const lbm::Real cell_measure = utils::pow<VS::D>(lbm::Real(1) / params.n);
                        return validation::runMonophaseValidatedInstance(
                            solver, std::forward<ExactSolutionFactory>(make_u_ex_fn)(params), cell_measure, run_policy
                        );
                    }
                );
            }

            [[nodiscard]] constexpr const Physics<VS::D>& physics() const noexcept { return physics_; }


        private:
            Physics<VS::D> physics_;
            SteadyStateRunSettings settings_;
            NuP nu_policy_;
            MaxItP max_it_policy_;

    };

} // namespace sim::cases::detail