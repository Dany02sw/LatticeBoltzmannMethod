#pragma once

#include <cstddef>
#include <utility>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/forcing/schemes/guo_forcing.hpp>
#include <lbm/solver/factories/bgk_srt_monophase_solver_factory.hpp>

#include <sim/setup/run_settings.hpp>
#include <sim/setup/physics.hpp>
#include <sim/setup/lattice_instance_params.hpp>
#include <sim/domain/channel/couette.hpp>
#include <sim/domain/axis/axis_side.hpp>
#include <sim/domain/utils/hypercube_factory.hpp>
#include <sim/forcing/poiseuille.hpp>
#include <sim/features/poiseuille.hpp>
#include <sim/features/mixed_couette_poiseuille.hpp>
#include <sim/exact/mixed_couette_poiseuille.hpp>
#include <sim/validation/concepts.hpp>
#include <sim/validation/lattice_domain_parameters.hpp>
#include <sim/validation/errors/compute_velocity_errors.hpp>
#include <sim/cases/detail/monophase_refinement_step.hpp>
#include <sim/cases/detail/finish_steady_state_run.hpp>
#include <sim/cases/detail/rest_initial_macro_state_factory.hpp>
#include <sim/cases/detail/moving_wall_constant_velocity_factory.hpp>
#include <sim/utils/resolve_axis.hpp>


namespace sim::cases {

    template <
        lbm::velocity::VelocitySet VS, lbm::grid::Layout<VS::D> L, std::size_t WallAxis,
        typename SolverFactory = lbm::solver::BgkSrtMonophaseSolverFactory<VS>
    >
    class WithMixedCouettePoiseuilleInstance {
        public:
            explicit WithMixedCouettePoiseuilleInstance(lbm::Real p) noexcept : p_{p} {}

            template <typename F>
            auto operator()(
                const setup::Physics<VS::D>& physics, const setup::SteadyStateRunSettings& settings,
                const setup::LatticeInstanceParams& params, F&& continuation
            ) const {
                constexpr domain::axis::AxisSide moving_wall_side = domain::axis::AxisSide::Plus;
                const auto sizes = domain::utils::makeHypercube<VS::D>(params.n);
                auto u_wall_fn = detail::makeMovingWallConstantVelocity<VS, WallAxis>(features::couetteVelocity(params.u, p_));
                auto dom = domain::channel::makeCouetteDomain<VS, L, WallAxis, moving_wall_side>(u_wall_fn, sizes);

                
                constexpr std::size_t flow_axis = utils::resolveAxis<WallAxis>();
                constexpr features::PoiseuilleKind kind = features::PoiseuilleKind::Plane;
                const auto forcing_scheme = forcing::makePoiseuilleForcing<VS, flow_axis, kind>(
                    lbm::forcing::GuoForcingFactory<VS>{}, params.nu, physics.rho_0, lbm::Real(params.n),
                    features::poiseuilleVelocity(params.u, p_)
                );

                const auto ic = detail::makeRestInitialMacroState<VS>(physics.rho_0);
                auto bgk_srt_solver = SolverFactory::make(dom, physics.rho_0, params.nu, ic, forcing_scheme);
                return detail::finishSteadyStateRun(dom, bgk_srt_solver, params, settings, std::forward<F>(continuation));
            }

        private:
            lbm::Real p_;
    };

    
    template <
        lbm::velocity::VelocitySet VS, lbm::grid::Layout<VS::D> L, std::size_t WallAxis,
        validation::RefinementsTraitsProvider Traits, validation::RefinementMapping<lbm::Real> NuP,
        validation::RefinementMapping<typename Traits::RefType, lbm::Iteration> MaxItP
    >
    class MixedCouettePoiseuilleRefinementStep {
        public:
            explicit MixedCouettePoiseuilleRefinementStep(
                setup::Physics<VS::D> physics, setup::SteadyStateRunSettings settings,
                NuP nu_policy, MaxItP max_it_policy, lbm::Real p
            ) noexcept :
                step_{std::move(physics), std::move(settings), std::move(nu_policy), std::move(max_it_policy)}, p_{p} {}


            [[nodiscard]] auto operator()(Traits::RefType ref) {
                return step_(
                    ref, WithMixedCouettePoiseuilleInstance<VS, L, WallAxis>{p_},
                    [this] (const setup::LatticeInstanceParams& params, lbm::Real cell_measure) {
                        exact::MixedCouettePoiseuilleExactSolution<VS::D, flow_axis_, WallAxis> sol{
                            params.nu, step_.physics().rho_0, lbm::Real(params.n), params.u, p_
                        };
                        return validation::ComputeVelocityErrors{std::move(sol), cell_measure};
                    }
                );
            }


        private:
            detail::SteadyStateMonophaseRefStep<VS, Traits, NuP, MaxItP> step_;
            static constexpr std::size_t flow_axis_ = utils::resolveAxis<WallAxis>();
            lbm::Real p_;

    };


    template <
        lbm::velocity::VelocitySet VS, lbm::grid::Layout<VS::D> L, std::size_t WallAxis,
        validation::RefinementsTraitsProvider Traits
    >
    class MixedCouettePoiseuilleRefinementStepFactory {
        public:
            explicit MixedCouettePoiseuilleRefinementStepFactory(lbm::Real p) noexcept : p_{p} {}

            template <
                validation::RefinementMapping<lbm::Real> NuP,
                validation::RefinementMapping<typename Traits::RefType, lbm::Iteration> MaxItP
            >
            [[nodiscard]] constexpr auto operator()(
                setup::Physics<VS::D> physics, setup::SteadyStateRunSettings settings,
                NuP nu_policy, MaxItP max_it_policy
            ) noexcept {
                return MixedCouettePoiseuilleRefinementStep<VS, L, WallAxis, Traits, NuP, MaxItP>{
                    std::move(physics), std::move(settings),
                    std::move(nu_policy), std::move(max_it_policy),
                    p_
                };
            }

        private:
            lbm::Real p_;
    };

} // namespace sim::cases