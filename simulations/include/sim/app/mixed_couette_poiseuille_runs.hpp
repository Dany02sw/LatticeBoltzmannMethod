#pragma once

#include <cstddef>
#include <array>
#include <format>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>

#include <sim/setup/physics.hpp>
#include <sim/setup/run_settings.hpp>
#include <sim/app/detail/conv_test_constants.hpp>
#include <sim/app/detail/conv_test_traits.hpp>
#include <sim/app/detail/run_convergence_tests_generic.hpp>
#include <sim/app/detail/forward_run_constants.hpp>
#include <sim/app/detail/default_template_parameters.hpp>
#include <sim/app/detail/run_kind.hpp>
#include <sim/app/detail/run_suite.hpp>
#include <sim/validation/runners/run_monophase_convergence_test.hpp>
#include <sim/runners/run_forward_steady_state.hpp>
#include <sim/cases/mixed_couette_poiseuille.hpp>


namespace sim::app {

    // --- Problem setups --- 
    enum class MixedCouettePoiseuilleCase { PureCouette, QuarterPoiseuille, Half, ThreeQuarterPoiseuille, PurePoiseuille, Count };

    inline constexpr std::array<lbm::Real, 5> mixed_couette_poiseuille_proportions{
        { lbm::Real(0), lbm::Real(0.25), lbm::Real(0.5), lbm::Real(0.75), lbm::Real(1) }
    };

    static_assert(mixed_couette_poiseuille_proportions.size() == static_cast<std::size_t>(MixedCouettePoiseuilleCase::Count));

    [[nodiscard]] constexpr lbm::Real mixedCouettePoiseuilleProportion(MixedCouettePoiseuilleCase c) noexcept {
        return mixed_couette_poiseuille_proportions[std::size_t(c)];
    }


    namespace detail {
    
        [[nodiscard]] constexpr setup::SteadyStateRunSettings mixedCouettePoiseuilleTestSettings(MixedCouettePoiseuilleCase c) noexcept {
            if (c == MixedCouettePoiseuilleCase::PureCouette) return detail::conv_test_exact_settings;
            else                                              return detail::conv_test_rates_settings;
        }
    
    } // namespace detail
    


    // --- Runners ---
    template <MixedCouettePoiseuilleCase C = MixedCouettePoiseuilleCase::Half>
    struct MixedCouettePoiseuilleConvergenceTest {
        template <
            lbm::velocity::VelocitySet VS, validation::ConvergenceTestTraits Traits,
            lbm::grid::Layout<VS::D> L = detail::DefaultLayout<VS::D>,
            std::size_t WallAxis       = detail::default_wall_axis
        >
        auto run(
            setup::Physics<VS::D>         physics     = detail::conv_test_physics<VS::D>,
            setup::SteadyStateRunSettings settings    = detail::mixedCouettePoiseuilleTestSettings(C),
            lbm::Iteration                max_it_base = detail::conv_test_max_it_base
        ) {
            return validation::runMonophaseConvergenceTest<VS, Traits>(
                physics, settings, max_it_base,
                cases::MixedCouettePoiseuilleRefinementStepFactory<VS, L, WallAxis, Traits>{
                    mixedCouettePoiseuilleProportion(C)
                }
            );
        }
    };



    template <lbm::velocity::VelocitySet VS, MixedCouettePoiseuilleCase C = MixedCouettePoiseuilleCase::Half>
    auto runMixedCouettePoiseuilleTests() {
        if constexpr (C == MixedCouettePoiseuilleCase::PureCouette) {
            return detail::runDefaultConvergenceTestsGeneric<VS, MixedCouettePoiseuilleConvergenceTest<C>, lbm::Coord(4)>();
        } else {
            return detail::runDefaultConvergenceTestsGeneric<VS, MixedCouettePoiseuilleConvergenceTest<C>>();
        }
        
    }

    

    template <
        lbm::velocity::VelocitySet VS,
        lbm::grid::Layout<VS::D> L = detail::DefaultLayout<VS::D>,
        std::size_t WallAxis       = detail::default_wall_axis
    >
    void runMixedCouettePoiseuilleForward(
        setup::Physics<VS::D>         physics    = detail::forward_run_physics<VS::D>,
        setup::SteadyStateRunSettings settings   = detail::forward_steady_state_run_settings,
        setup::LatticeRunParams       run_params = detail::forwardRunParams<VS::D, detail::RunKind::SteadyState>(),
        lbm::Real                     proportion = lbm::Real(0.5)
    ) {
        runners::runForwardSteadyState<VS>(
            physics, settings, run_params,
            cases::WithMixedCouettePoiseuilleInstance<VS, L, WallAxis>{proportion},
            std::format("mixed_couette_poiseuille_p{}", proportion)
        );
    }

    template <
        lbm::velocity::VelocitySet VS,
        lbm::grid::Layout<VS::D> L = detail::DefaultLayout<VS::D>,
        std::size_t WallAxis       = detail::default_wall_axis
    >
    void runMixedCouettePoiseuilleForward(
        MixedCouettePoiseuilleCase    c,
        setup::Physics<VS::D>         physics    = detail::forward_run_physics<VS::D>,
        setup::SteadyStateRunSettings settings   = detail::forward_steady_state_run_settings,
        setup::LatticeRunParams       run_params = detail::forwardRunParams<VS::D, detail::RunKind::SteadyState>()
    ) {
        runMixedCouettePoiseuilleForward<VS, L, WallAxis>(physics, settings, run_params, mixedCouettePoiseuilleProportion(c));
    }

    

    template <lbm::velocity::VelocitySet VS, MixedCouettePoiseuilleCase C>
    void runMixedCouettePoiseuilleDefaultEntry() {
        runMixedCouettePoiseuilleTests<VS, C>();
        runMixedCouettePoiseuilleForward<VS>(C);
    }

    

    template <
        lbm::velocity::VelocitySet VS,
        lbm::grid::Layout<VS::D> L = detail::DefaultLayout<VS::D>,
        std::size_t WallAxis       = detail::default_wall_axis
    >
    void runMixedCouettePoiseuilleForwardSuite(
        setup::Physics<VS::D>         physics    = detail::forward_run_physics<VS::D>,
        setup::SteadyStateRunSettings settings   = detail::forward_steady_state_run_settings,
        setup::LatticeRunParams       run_params = detail::forwardRunParams<VS::D, detail::RunKind::SteadyState>()
    ) {
        detail::runSuite<MixedCouettePoiseuilleCase>(
            [=](MixedCouettePoiseuilleCase c) {
                runMixedCouettePoiseuilleForward<VS, L, WallAxis>(c, physics, settings, run_params);
            }
        );
    }


} // namespace sim::app