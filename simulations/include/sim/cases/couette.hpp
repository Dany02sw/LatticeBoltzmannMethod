#pragma once

#include <cstddef>
#include <utility>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/postprocess/errors/errors.hpp>
#include <lbm/forcing/schemes/no_forcing.hpp>
#include <lbm/moments/initial_macro_state.hpp>
#include <lbm/solver/factories/bgk_srt_monophase_solver_factory.hpp>

#include <sim/steady_state_run_settings.hpp>
#include <sim/physics.hpp>
#include <sim/lattice_instance_params.hpp>
#include <sim/domain/axis/axis_side.hpp>
#include <sim/domain/channel/couette.hpp>
#include <sim/domain/utils/hypercube_factory.hpp>
#include <sim/exact/couette.hpp>
#include <sim/validation/concepts.hpp>
#include <sim/validation/lattice_domain_parameters.hpp>
#include <sim/utils/pow.hpp>
#include <sim/cases/detail/resolve_flow_axis.hpp>
#include <sim/cases/detail/resolve_instance_params.hpp>
#include <sim/cases/detail/monophase_refinement_step.hpp>
#include <sim/cases/detail/moving_wall_constant_velocity_factory.hpp>
#include <sim/cases/detail/finish_steady_state_run.hpp>


namespace sim::cases {

    template <lbm::velocity::VelocitySet VS, lbm::grid::Layout<VS::D> L, std::size_t WallAxisIdx>
    struct WithCouetteInstance {
        template <typename F>
        auto operator()(
            const Physics<VS::D>& physics, const SteadyStateRunSettings& settings,
            const LatticeInstanceParams& params, F&& continuation
        ) const {
            constexpr domain::axis::AxisSide moving_wall_side = domain::axis::AxisSide::Plus;
            auto u_wall_fn = detail::makeMovingWallConstantVelocity<VS, WallAxisIdx>(params.u);
            const auto sizes = domain::utils::makeHypercube<VS::D>(params.n);
            auto dom = domain::channel::makeCouetteDomain<VS, L, WallAxisIdx, moving_wall_side>(u_wall_fn, sizes);
            const auto ic = lbm::moments::makeConstantInitialMacroState<VS>(physics.rho_0, physics.u_0);
            auto forcing = lbm::forcing::NoForcing<VS>{};
            auto bgk_srt_solver = lbm::solver::makeBgkSrtMonophaseSolver(dom, params.nu, ic, std::move(forcing));
            return detail::finishSteadyStateRun(dom, bgk_srt_solver, params, settings, std::forward<F>(continuation));
        }
    };


    template <
        lbm::velocity::VelocitySet VS,
        lbm::grid::Layout<VS::D> L,
        std::size_t WallAxisIdx,
        validation::RefinementsTraitsProvider Traits,
        validation::RefinementMapping<lbm::Real> NuP,
        validation::RefinementMapping<typename Traits::RefType, lbm::Iteration> MaxItP
    >
    class CouetteRefinementStep {
        public:
            explicit CouetteRefinementStep(
                Physics<VS::D> physics, SteadyStateRunSettings settings,
                NuP nu_policy, MaxItP max_it_policy
            ) noexcept :
                step_{std::move(physics), std::move(settings), std::move(nu_policy), std::move(max_it_policy)} {}


            [[nodiscard]] lbm::postprocess::Errors operator()(Traits::RefType ref) {
                return step_(
                    ref, WithCouetteInstance<VS, L, WallAxisIdx>{},
                    [] (const LatticeInstanceParams& p) {
                        return exact::CouetteExactSolution<VS::D, flow_axis_, WallAxisIdx>{lbm::Real(p.n), p.u};
                    }
                );
            }


        private:
            detail::MonophaseRefinementStep<VS, Traits, NuP, MaxItP> step_;
            static constexpr std::size_t flow_axis_ = detail::resolveFlowAxis<WallAxisIdx>();

    };


    template <
        lbm::velocity::VelocitySet VS,
        lbm::grid::Layout<VS::D> L,
        std::size_t WallAxisIdx,
        validation::RefinementsTraitsProvider Traits,
        validation::RefinementMapping<lbm::Real> NuP,
        validation::RefinementMapping<typename Traits::RefType, lbm::Iteration> MaxItP
    >
    [[nodiscard]] constexpr auto makeCouetteRefinementStep(
        Physics<VS::D> physics, SteadyStateRunSettings settings,
        NuP nu_policy, MaxItP max_it_policy
    ) noexcept {
        return CouetteRefinementStep<VS, L, WallAxisIdx, Traits, NuP, MaxItP>{
            std::move(physics), std::move(settings),
            std::move(nu_policy), std::move(max_it_policy)
        };
    }


    template <
        lbm::velocity::VelocitySet VS,
        lbm::grid::Layout<VS::D> L,
        std::size_t WallAxisIdx,
        validation::RefinementsTraitsProvider Traits
    >
    struct CouetteRefinementStepFactory {
        template <
            validation::RefinementMapping<lbm::Real> NuP,
            validation::RefinementMapping<typename Traits::RefType, lbm::Iteration> MaxItP
        >
        [[nodiscard]] constexpr auto operator()(
            Physics<VS::D> physics, SteadyStateRunSettings settings,
            NuP nu_policy, MaxItP max_it_policy
        ) noexcept {
            return makeCouetteRefinementStep<VS, L, WallAxisIdx, Traits>(
                std::move(physics), std::move(settings), std::move(nu_policy), std::move(max_it_policy)
            );
        }
    };

} // namespace sim::cases