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
#include <sim/domain/channel/poiseuille.hpp>
#include <sim/domain/utils/hypercube_factory.hpp>
#include <sim/exact/plane_poiseuille.hpp>
#include <sim/validation/concepts.hpp>
#include <sim/validation/lattice_domain_parameters.hpp>
#include <sim/validation/errors/compute_velocity_errors.hpp>
#include <sim/cases/detail/monophase_refinement_step.hpp>
#include <sim/cases/detail/plane_poiseuille_forcing_block.hpp>
#include <sim/cases/detail/finish_rest_ic_steady_state_run.hpp>
#include <sim/utils/resolve_axis.hpp>


namespace sim::cases {

    template <
        lbm::velocity::VelocitySet VS, lbm::grid::Layout<VS::D> L, std::size_t WallAxis,
        typename SolverFactory = lbm::solver::BgkSrtMonophaseSolverFactory<VS>
    >
    struct WithPlanePoiseuilleInstance {
        template <typename F>
        auto operator()(
            const setup::Physics<VS::D>& physics, const setup::SteadyStateRunSettings& settings,
            const setup::LatticeInstanceParams& params, F&& continuation
        ) const {   
            const auto sizes = domain::utils::makeHypercube<VS::D>(params.n);
            auto dom = domain::channel::makePoiseuilleDomain<VS, L, WallAxis>(sizes);
            
            const auto forcing = detail::planePoiseuilleForcingBlock<VS, WallAxis>(params.u, physics, params);
            return detail::finishRestIcSteadyStateRun<VS, SolverFactory>(
                dom, physics, params, settings, forcing, std::forward<F>(continuation)
            );
        }
    };

    
    template <
        lbm::velocity::VelocitySet VS,
        lbm::grid::Layout<VS::D> L,
        std::size_t WallAxis,
        validation::RefinementsTraitsProvider Traits,
        validation::RefinementMapping<lbm::Real> NuP,
        validation::RefinementMapping<typename Traits::RefType, lbm::Iteration> MaxItP,
        typename SolverFactory = lbm::solver::BgkSrtMonophaseSolverFactory<VS>
    >
    class PlanePoiseuilleRefinementStep {
        public:
            explicit PlanePoiseuilleRefinementStep(
                setup::Physics<VS::D> physics, setup::SteadyStateRunSettings settings,
                NuP nu_policy, MaxItP max_it_policy
            ) noexcept :
                step_{std::move(physics), std::move(settings), std::move(nu_policy), std::move(max_it_policy)} {}


            [[nodiscard]] auto operator()(Traits::RefType ref) {
                return step_(
                    ref, WithPlanePoiseuilleInstance<VS, L, WallAxis, SolverFactory>{},
                    [this] (const setup::LatticeInstanceParams& p, lbm::Real cell_measure) {
                        exact::PlanePoiseuilleExactSolution<VS::D, flow_axis_, WallAxis> sol{p.nu, step_.physics().rho_0, lbm::Real(p.n), p.u};
                        return validation::ComputeVelocityErrors{std::move(sol), cell_measure};
                    }
                );
            }


        private:
            detail::SteadyStateMonophaseRefStep<VS, Traits, NuP, MaxItP> step_;
            static constexpr std::size_t flow_axis_ = utils::resolveAxis<WallAxis>();

    };


    template <
        lbm::velocity::VelocitySet VS,
        lbm::grid::Layout<VS::D> L,
        std::size_t WallAxis,
        validation::RefinementsTraitsProvider Traits,
        typename SolverFactory = lbm::solver::BgkSrtMonophaseSolverFactory<VS>
    >
    struct PlanePoiseuilleRefinementStepFactory {
        template <
            validation::RefinementMapping<lbm::Real> NuP,
            validation::RefinementMapping<typename Traits::RefType, lbm::Iteration> MaxItP
        >
        [[nodiscard]] constexpr auto operator()(
            setup::Physics<VS::D> physics, setup::SteadyStateRunSettings settings,
            NuP nu_policy, MaxItP max_it_policy
        ) noexcept {
            return PlanePoiseuilleRefinementStep<VS, L, WallAxis, Traits, NuP, MaxItP, SolverFactory>{
                std::move(physics), std::move(settings),
                std::move(nu_policy), std::move(max_it_policy)
            };
        }
    };

} // namespace sim::cases