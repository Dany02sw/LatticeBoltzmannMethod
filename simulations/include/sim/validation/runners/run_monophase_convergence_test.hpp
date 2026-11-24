#pragma once

#include <utility>

#include <lbm/velocity/concepts.hpp>
#include <lbm/postprocess/errors/error_series.hpp>
#include <lbm/postprocess/errors/convergence_report.hpp>

#include <sim/setup/physics.hpp>
#include <sim/setup/run_settings.hpp>
#include <sim/validation/convergence_test_traits_concepts.hpp>
#include <sim/validation/factories/refinements_factory.hpp>
#include <sim/validation/factories/refinement_policies_factory.hpp>
#include <sim/validation/runners/sweep.hpp>
#include <sim/io/convergence_kind_header.hpp>


namespace sim::validation {

    template <
        lbm::velocity::VelocitySet VS,
        ConvergenceTestTraits Traits,
        typename StepFnFactory
    >
    lbm::postprocess::ErrorSeries<Traits::n_ref> runMonophaseConvergenceTest(
        const setup::Physics<VS::D>& physics, const setup::SteadyStateRunSettings& settings,
        lbm::Iteration max_it_base, StepFnFactory&& step_factory
    ) {
        constexpr std::size_t n_ref = Traits::n_ref;
        constexpr auto refinements = makeRefinements<n_ref>(Traits::ref_base_value, Traits::ref_factor);
        const auto policies = makeRefinementPolicies<Traits, VS>(physics, max_it_base);
        auto step = std::forward<StepFnFactory>(step_factory)(physics, settings, policies.nu, policies.max_it);
        lbm::postprocess::ErrorSeries<n_ref> error_series = sweep(refinements, step, policies.x_ref);
        lbm::postprocess::printConvergenceTable(error_series, io::toStringView(Traits::kind));
        return error_series;
    }

} // namespace sim::validation