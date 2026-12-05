#pragma once

#include <cstddef>
#include <utility>

#include <tbx/math/pow.hpp>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/forcing/schemes/guo_forcing.hpp>
#include <lbm/solver/factories/bgk_srt_monophase_solver_factory.hpp>

#include <sim/setup/run_settings.hpp>
#include <sim/setup/physics.hpp>
#include <sim/setup/lattice_instance_params.hpp>
#include <sim/domain/pipe/hagen_poiseuille.hpp>
#include <sim/forcing/poiseuille.hpp>
#include <sim/features/poiseuille.hpp>
#include <sim/exact/hagen_poiseuille.hpp>
#include <sim/validation/concepts.hpp>
#include <sim/validation/lattice_domain_parameters.hpp>
#include <sim/validation/errors/compute_velocity_errors.hpp>
#include <sim/cases/detail/monophase_refinement_step.hpp>
#include <sim/cases/detail/resolve_flow_axis.hpp>
#include <sim/cases/detail/resolve_instance_params.hpp>
#include <sim/cases/detail/finish_steady_state_run.hpp>
#include <sim/cases/detail/rest_initial_macro_state_factory.hpp>


namespace sim::cases {

    namespace detail {

        /// @details Integer division is needed
        [[nodiscard]] inline constexpr lbm::Coord hagenRadius(lbm::Coord n) noexcept {
            return n / 2;
        }

    } // namespace detail

    template <
        lbm::velocity::VelocitySet VS, lbm::grid::Layout<VS::D> L, std::size_t FlowAxis,
        typename SolverFactory = lbm::solver::BgkSrtMonophaseSolverFactory<VS>
    >
    struct WithHagenPoiseuilleInstance {
        template <typename F>
        auto operator()(
            const setup::Physics<VS::D>& physics, const setup::SteadyStateRunSettings& settings,
            const setup::LatticeInstanceParams& params, F&& continuation
        ) const {
            constexpr features::PoiseuilleKind kind = features::PoiseuilleKind::Hagen;
            const lbm::Coord radius = detail::hagenRadius(params.n);
            auto dom = domain::pipe::makeHagenPoiseuilleDomain<VS, L, FlowAxis>(radius, params.n);
            const auto ic = detail::makeRestInitialMacroState<VS>(physics.rho_0);
            const auto forcing_scheme = forcing::makePoiseuilleForcing<VS, FlowAxis, kind>(
                lbm::forcing::GuoForcingFactory<VS>{}, params.nu, physics.rho_0, lbm::Real(2 * radius), params.u
            );
            auto bgk_srt_solver = SolverFactory::make(dom, physics.rho_0, params.nu, ic, forcing_scheme);
            return detail::finishSteadyStateRun(dom, bgk_srt_solver, params, settings, std::forward<F>(continuation));
        }
    };

    
    template <
        lbm::velocity::VelocitySet VS,
        lbm::grid::Layout<VS::D> L,
        std::size_t FlowAxis,
        validation::RefinementsTraitsProvider Traits,
        validation::RefinementMapping<lbm::Real> NuP,
        validation::RefinementMapping<typename Traits::RefType, lbm::Iteration> MaxItP
    >
    class HagenPoiseuilleRefinementStep {
        public:
            explicit HagenPoiseuilleRefinementStep(
                setup::Physics<VS::D> physics, setup::SteadyStateRunSettings settings,
                NuP nu_policy, MaxItP max_it_policy
            ) noexcept :
                step_{std::move(physics), std::move(settings), std::move(nu_policy), std::move(max_it_policy)} {}


            [[nodiscard]] auto operator()(Traits::RefType ref) {
                return step_(
                    ref, WithHagenPoiseuilleInstance<VS, L, FlowAxis>{},
                    [this] (const setup::LatticeInstanceParams& p, lbm::Real) {
                        const lbm::Coord radius = detail::hagenRadius(p.n);
                        const lbm::Real cell_measure = tbx::math::pow<VS::D>(lbm::Real(1) / lbm::Real(2 * radius + 1));
                        exact::HagenPoiseuilleExactSolution<FlowAxis> sol{
                            p.nu, step_.physics().rho_0, radius, p.u
                        };
                        return validation::ComputeVelocityErrors{std::move(sol), cell_measure};
                    }
                );
            }


        private:
            detail::SteadyStateMonophaseRefStep<VS, Traits, NuP, MaxItP> step_;

    };


    template <
        lbm::velocity::VelocitySet VS,
        lbm::grid::Layout<VS::D> L,
        std::size_t FlowAxis,
        validation::RefinementsTraitsProvider Traits
    >
    struct HagenPoiseuilleRefinementStepFactory {
        template <
            validation::RefinementMapping<lbm::Real> NuP,
            validation::RefinementMapping<typename Traits::RefType, lbm::Iteration> MaxItP
        >
        [[nodiscard]] constexpr auto operator()(
            setup::Physics<VS::D> physics, setup::SteadyStateRunSettings settings,
            NuP nu_policy, MaxItP max_it_policy
        ) noexcept {
            return HagenPoiseuilleRefinementStep<VS, L, FlowAxis, Traits, NuP, MaxItP>{
                std::move(physics), std::move(settings),
                std::move(nu_policy), std::move(max_it_policy)
            };
        }
    };

} // namespace sim::cases