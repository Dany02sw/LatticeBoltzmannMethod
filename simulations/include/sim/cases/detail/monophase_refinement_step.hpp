#pragma once

#include <utility>

#include <tbx/math/pow.hpp>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/postprocess/errors/errors.hpp>

#include <sim/setup/physics.hpp>
#include <sim/setup/run_settings.hpp>
#include <sim/setup/lattice_instance_params.hpp>
#include <sim/domain/axis/axis_side.hpp>
#include <sim/domain/utils/hypercube_factory.hpp>
#include <sim/validation/concepts.hpp>
#include <sim/validation/lattice_domain_parameters.hpp>
#include <sim/validation/runners/run_monophase_validated_instance.hpp>
#include <sim/cases/concepts.hpp>
#include <sim/cases/detail/resolve_flow_axis.hpp>
#include <sim/cases/detail/resolve_instance_params.hpp>


namespace sim::cases::detail {

    template <
        lbm::velocity::VelocitySet VS,
        validation::RefinementsTraitsProvider Traits,
        validation::RefinementMapping<lbm::Real> NuP,
        validation::RefinementMapping<typename Traits::RefType, lbm::Iteration> MaxItP,
        typename RunSettings
    >
    class MonophaseRefinementStep {
        public:
            explicit MonophaseRefinementStep(
                setup::Physics<VS::D> physics, RunSettings settings,
                NuP nu_policy, MaxItP max_it_policy
            ) noexcept :
                physics_{std::move(physics)}, settings_{std::move(settings)},
                nu_policy_{std::move(nu_policy)}, max_it_policy_{std::move(max_it_policy)} {}


            template <MonophaseInstance<VS, RunSettings> WI, typename ComputeErrorsFnFactory>
            [[nodiscard]] auto operator()(
                Traits::RefType ref, WI with_instance, ComputeErrorsFnFactory&& make_compute_errors_fn
            ) {
                const setup::LatticeInstanceParams params = detail::resolveInstanceParams<Traits>(ref, nu_policy_, max_it_policy_);
                return with_instance(
                    physics_, settings_, params,
                    [&] (auto& solver, auto& run_policy) {
                        const lbm::Real cell_measure = tbx::math::pow<VS::D>(lbm::Real(1) / params.n);
                        return validation::runMonophaseValidatedInstance(
                            solver, run_policy,
                            std::forward<ComputeErrorsFnFactory>(make_compute_errors_fn)(params, cell_measure)
                        );
                    }
                );
            }

            [[nodiscard]] constexpr const setup::Physics<VS::D>& physics() const noexcept { return physics_; }


        private:
            setup::Physics<VS::D> physics_;
            RunSettings settings_;
            NuP nu_policy_;
            MaxItP max_it_policy_;

    };


    template <typename VS, typename Traits, typename NuP, typename MaxItP>
    using SteadyStateMonophaseRefStep = MonophaseRefinementStep<VS, Traits, NuP, MaxItP, setup::SteadyStateRunSettings>;

    template <typename VS, typename Traits, typename NuP, typename MaxItP>
    using UnsteadyMonophaseRefStep = MonophaseRefinementStep<VS, Traits, NuP, MaxItP, setup::NoRunSettings>;

} // namespace sim::cases::detail