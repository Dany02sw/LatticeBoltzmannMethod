#pragma once

#include <cstddef>
#include <utility>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/postprocess/errors/errors.hpp>
#include <lbm/forcing/schemes/guo_forcing.hpp>
#include <lbm/moments/initial_macro_state.hpp>
#include <lbm/solver/factories/bgk_srt_monophase_solver_factory.hpp>

#include <sim/steady_state_run_settings.hpp>
#include <sim/physics.hpp>
#include <sim/lattice_instance_params.hpp>
#include <sim/domain/channel/duct.hpp>
#include <sim/domain/utils/hypercube_factory.hpp>
#include <sim/forcing/duct.hpp>
#include <sim/features/duct.hpp>
#include <sim/exact/duct.hpp>
#include <sim/validation/concepts.hpp>
#include <sim/validation/lattice_domain_parameters.hpp>
#include <sim/utils/pow.hpp>
#include <sim/cases/detail/monophase_refinement_step.hpp>
#include <sim/cases/detail/resolve_instance_params.hpp>
#include <sim/cases/detail/finish_steady_state_run.hpp>


namespace sim::cases {

    namespace detail {
    
        [[nodiscard]] inline constexpr lbm::Real halfLength(lbm::Coord n) noexcept {
            return lbm::Real(0.5 * n);
        }
    
    } // namespace detail

    template <lbm::velocity::VelocitySet VS, lbm::grid::Layout<VS::D> L, std::size_t FlowAxis, std::size_t NTerms>
    struct WithDuctInstance {
        template <typename F>
        auto operator()(
            const Physics<VS::D>& physics, const SteadyStateRunSettings& settings,
            const LatticeInstanceParams& params, F&& continuation
        ) const {
            const auto sizes = domain::utils::makeHypercube<VS::D>(params.n);
            auto dom = domain::channel::makeDuctDomain<VS, L, FlowAxis>(sizes);
            const auto ic = lbm::moments::makeConstantInitialMacroState<VS>(physics.rho_0, physics.u_0);
            const lbm::Real half_n = detail::halfLength(params.n);
            const auto forcing_scheme = forcing::makeDuctForcing<VS, FlowAxis, NTerms>(
                lbm::forcing::GuoForcingFactory<VS>{}, params.nu, physics.rho_0, half_n, half_n, params.u
            );
            auto bgk_srt_solver = lbm::solver::makeBgkSrtMonophaseSolver(dom, params.nu, ic, forcing_scheme);
            return detail::finishSteadyStateRun(dom, bgk_srt_solver, params, settings, std::forward<F>(continuation));
        }
    };

    
    template <
        lbm::velocity::VelocitySet VS,
        lbm::grid::Layout<VS::D> L,
        std::size_t FlowAxis,
        std::size_t ForceDomainAxis,
        std::size_t NTerms,
        validation::RefinementsTraitsProvider Traits,
        validation::RefinementMapping<lbm::Real> NuP,
        validation::RefinementMapping<typename Traits::RefType, lbm::Iteration> MaxItP
    >
    class DuctRefinementStep {
        public:
            explicit DuctRefinementStep(
                Physics<VS::D> physics, SteadyStateRunSettings settings,
                NuP nu_policy, MaxItP max_it_policy
            ) noexcept :
                step_{std::move(physics), std::move(settings), std::move(nu_policy), std::move(max_it_policy)} {}


            [[nodiscard]] lbm::postprocess::Errors operator()(Traits::RefType ref) {
                return step_(
                    ref, WithDuctInstance<VS, L, FlowAxis, NTerms>{},
                    [this] (const LatticeInstanceParams& p) {
                        const lbm::Real half_n = detail::halfLength(p.n);
                        return exact::DuctExactSolution<FlowAxis, ForceDomainAxis, NTerms>{half_n, half_n, p.u};
                    }
                );
            }


        private:
            detail::MonophaseRefinementStep<VS, Traits, NuP, MaxItP> step_;

    };

    template <
        lbm::velocity::VelocitySet VS,
        lbm::grid::Layout<VS::D> L,
        std::size_t FlowAxis,
        std::size_t ForceDomainAxis,
        std::size_t NTerms,
        validation::RefinementsTraitsProvider Traits,
        validation::RefinementMapping<lbm::Real> NuP,
        validation::RefinementMapping<typename Traits::RefType, lbm::Iteration> MaxItP
    >
    [[nodiscard]] constexpr auto makeDuctRefinementStep(
        Physics<VS::D> physics, SteadyStateRunSettings settings,
        NuP nu_policy, MaxItP max_it_policy
    ) noexcept {
        return DuctRefinementStep<VS, L, FlowAxis, ForceDomainAxis, NTerms, Traits, NuP, MaxItP>{
            std::move(physics), std::move(settings),
            std::move(nu_policy), std::move(max_it_policy)
        };
    }


    template <
        lbm::velocity::VelocitySet VS,
        lbm::grid::Layout<VS::D> L,
        std::size_t FlowAxis,
        std::size_t ForceDomainAxis,
        std::size_t NTerms,
        validation::RefinementsTraitsProvider Traits
    >
    struct DuctRefinementStepFactory {
        template <
            validation::RefinementMapping<lbm::Real> NuP,
            validation::RefinementMapping<typename Traits::RefType, lbm::Iteration> MaxItP
        >
        [[nodiscard]] constexpr auto operator()(
            Physics<VS::D> physics, SteadyStateRunSettings settings,
            NuP nu_policy, MaxItP max_it_policy
        ) noexcept {
            return makeDuctRefinementStep<VS, L, FlowAxis, ForceDomainAxis, NTerms, Traits>(
                std::move(physics), std::move(settings), std::move(nu_policy), std::move(max_it_policy)
            );
        }
    };

} // namespace sim::cases