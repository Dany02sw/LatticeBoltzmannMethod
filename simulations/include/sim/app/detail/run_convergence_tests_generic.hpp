#pragma once

#include <concepts>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <sim/app/detail/conv_test_traits.hpp>
#include <sim/validation/convergence_test_traits_concepts.hpp>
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


    template <lbm::velocity::VelocitySet VS, typename Case, lbm::Coord N0 = lbm::Coord(2)>
        requires
            ConvergenceTestCase<Case, VS, GridTestTraits<N0>> &&
            ConvergenceTestCase<Case, VS, MachTestTraits>
    auto runConvergenceTestsGeneric() {
        return runners::runConvergenceTestsMain(
            [] { return Case{}.template run<VS, GridTestTraits<N0>>(); },
            [] { return Case{}.template run<VS, MachTestTraits>(); }
        );
    }

} // namespace sim::app:;detail