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
#include <sim/domain/axis/axis_side.hpp>
#include <sim/features/mixed_couette_poiseuille.hpp>
#include <sim/exact/mixed_couette_poiseuille.hpp>
#include <sim/validation/concepts.hpp>
#include <sim/validation/lattice_domain_parameters.hpp>
#include <sim/validation/errors/compute_velocity_errors.hpp>
#include <sim/cases/detail/monophase_refinement_step.hpp>
#include <sim/cases/detail/couette_domain_block.hpp>
#include <sim/cases/detail/plane_poiseuille_forcing_block.hpp>
#include <sim/cases/detail/finish_rest_ic_steady_state_run.hpp>
#include <sim/utils/resolve_axis.hpp>


namespace sim::cases {

    template <
        lbm::velocity::VelocitySet VS, lbm::grid::Layout<VS::D> L, std::size_t WallAxis,
        typename SolverFactory = lbm::solver::BgkSrtMonophaseSolverFactory<VS>,
        domain::axis::AxisSide MovingWallSide = domain::axis::AxisSide::Plus
    >
    class WithMixedCouettePoiseuilleInstance {
        public:
            explicit WithMixedCouettePoiseuilleInstance(lbm::Real p) noexcept : p_{p} {}

            template <typename F>
            auto operator()(
                const setup::Physics<VS::D>& physics, const setup::SteadyStateRunSettings& settings,
                const setup::LatticeInstanceParams& params, F&& continuation
            ) const {
                auto dom = detail::couetteDomainBlock<VS, L, WallAxis, MovingWallSide>(
                    params.n, features::couetteVelocity(params.u, p_)
                );
                const auto forcing = detail::planePoiseuilleForcingBlock<VS, WallAxis>(
                    features::poiseuilleVelocity(params.u, p_), physics, params
                );
                return detail::finishRestIcSteadyStateRun<VS, SolverFactory>(
                    dom, physics, params, settings, forcing, std::forward<F>(continuation)
                );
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