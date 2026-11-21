#pragma once

#include <cstddef>
#include <utility>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/postprocess/errors/errors.hpp>
#include <lbm/forcing/schemes/no_forcing.hpp>
#include <lbm/moments/initial_macro_state.hpp>
#include <lbm/solver/monophase_model_factories.hpp>
#include <lbm/solver/run_policies_factories.hpp>
#include <lbm/utils/constant_direction_vector_field.hpp>

#include <sim/steady_state_run_settings.hpp>
#include <sim/physics.hpp>
#include <sim/domain/axis/axis_side.hpp>
#include <sim/domain/channel/couette.hpp>
#include <sim/domain/utils/hypercube_factory.hpp>
#include <sim/exact/couette.hpp>
#include <sim/validation/concepts.hpp>
#include <sim/validation/lattice_domain_parameters.hpp>
#include <sim/validation/run_monophase_validated_instance.hpp>
#include <sim/utils/pow.hpp>


namespace sim::cases {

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
                physics_{std::move(physics)}, settings_{std::move(settings)},
                nu_policy_{std::move(nu_policy)}, max_it_policy_{std::move(max_it_policy)} {}


            [[nodiscard]] lbm::postprocess::Errors operator()(Traits::RefType ref) {
                const auto [n, u_wall] = validation::latticeDomainParameters<Traits>(ref);
                auto u_wall_fn = lbm::utils::constantDirectionVectorField<VS::D, flow_axis_>(u_wall);
                const lbm::Real real_n = lbm::Real(n);
                const lbm::Real nu = nu_policy_(u_wall);
                const lbm::Iteration max_it = max_it_policy_(ref);
                const auto sizes = domain::utils::makeHypercube<VS::D>(n);
                auto dom = domain::channel::makeCouetteDomain<VS, L, WallAxisIdx, axis_side_>(u_wall_fn, sizes);
                const auto ic = lbm::moments::makeConstantInitialMacroState<VS>(physics_.rho_0, physics_.u_0);
                auto forcing = lbm::forcing::NoForcing<VS>{};
                auto bgk_srt_solver = lbm::solver::makeBgkSrtMonophaseSolver(dom, nu, ic, std::move(forcing));
                auto steady_state_run_policy = lbm::solver::makeDefaultSteadyStateRunPolicy(dom, max_it, settings_.tol, settings_.check_every, settings_.log_every);
                const auto u_ex_fn = exact::CouetteExactSolution<VS::D, flow_axis_, WallAxisIdx>{real_n, u_wall};
                const lbm::Real cell_measure = utils::pow<VS::D>(lbm::Real(1) / n);
                return validation::runMonophaseValidatedInstance(bgk_srt_solver, u_ex_fn, cell_measure, steady_state_run_policy);
            }


        private:
            Physics<VS::D> physics_;
            SteadyStateRunSettings settings_;
            NuP nu_policy_;
            MaxItP max_it_policy_;
            static constexpr std::size_t flow_axis_ = (WallAxisIdx == 0) ? 1 : 0;
            static constexpr domain::axis::AxisSide axis_side_ = domain::axis::AxisSide::Plus;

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