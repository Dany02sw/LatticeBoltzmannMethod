#pragma once

#include <concepts>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <sim/app/detail/conv_test_traits.hpp>
#include <sim/validation/convergence_test_traits_concepts.hpp>
#include <sim/validation/descriptors/convergence_kind.hpp>
#include <sim/validation/descriptors/time_scale_kind.hpp>
#include <sim/runners/run_convergence_tests_main.hpp>

namespace sim::app::detail {

    template <typename Case, typename VS, typename Traits>
    concept ConvergenceTestCase =
        lbm::velocity::VelocitySet<VS> &&
        validation::ConvergenceTestTraits<Traits> &&
        std::default_initializable<Case> &&
        requires (Case c) {
            c.template run<VS, Traits>();
        };

    
    template <lbm::velocity::VelocitySet VS, typename Case, typename... TraitsPack>
        requires (ConvergenceTestCase<Case, VS, TraitsPack> && ...) && (sizeof...(TraitsPack) >= 1)
    auto runConvergenceTestsGeneric() {
        return runners::runConvergenceTestsMain(
            [] { return Case{}.template run<VS, TraitsPack>(); }...
        );
    }


    template <
        lbm::velocity::VelocitySet VS, typename Case,
        lbm::Coord N0 = lbm::Coord(2), validation::TimeScaleKind TS = validation::TimeScaleKind::Diffusive
    >
    auto runDefaultConvergenceTestsGeneric() {
        return runConvergenceTestsGeneric<VS, Case, GridTestTraits<N0, TS>, MachTestTraits<TS>>();
    } 

} // namespace sim::app::detail