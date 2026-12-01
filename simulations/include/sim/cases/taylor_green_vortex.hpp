#pragma once

#include <utility>
#include <cmath>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/postprocess/errors/errors.hpp>
#include <lbm/forcing/schemes/no_forcing.hpp>
#include <lbm/moments/initial_macro_state.hpp>
#include <lbm/solver/factories/bgk_srt_monophase_solver_factory.hpp>

#include <sim/setup/run_settings.hpp>
#include <sim/setup/physics.hpp>
#include <sim/setup/lattice_instance_params.hpp>
#include <sim/domain/box/taylor_green_vortex.hpp>
#include <sim/exact/taylor_green_vortex.hpp>
#include <sim/features/periodic_domain_wave_number.hpp>
#include <sim/validation/concepts.hpp>
#include <sim/validation/lattice_domain_parameters.hpp>
#include <sim/validation/errors/field_validation.hpp>
#include <sim/validation/errors/compute_macro_state_errors.hpp>
#include <sim/cases/detail/resolve_instance_params.hpp>
#include <sim/cases/detail/monophase_refinement_step.hpp>
#include <sim/cases/detail/finish_unsteady_run.hpp>
#include <sim/io/field_names.hpp>


namespace sim::cases {

    namespace detail {
    
        template <lbm::velocity::VelocitySet VS>
        [[nodiscard]] auto makeTaylorGreenVortexInitialMacroState(
            const exact::TaylorGreenVortex2DExactSolution<VS::D>& exact
        ) noexcept {
            return lbm::moments::makeInitialMacroState<VS>(
                exact.wrapDensityExact(0), exact.wrapVelocityExact(0)
            );
        }
    
    } // namespace detail


    template <lbm::velocity::VelocitySet VS, lbm::grid::Layout<VS::D> L>
    struct WithTaylorGreenVortexInstance {
        template <typename F>
        auto operator()(
            const setup::Physics<VS::D>& physics, const auto&, const setup::LatticeInstanceParams& params,
            F&& continuation
        ) const {
            const auto sizes = domain::utils::makeHypercube<VS::D>(params.n);
            auto dom = domain::box::makeTaylorGreenVortexDomain<VS, L>(sizes);
            const lbm::Real k = features::periodicDomainWaveNumber(params.n);
            const exact::TaylorGreenVortex2DExactSolution<VS::D> sol{physics.rho_0, params.u, params.nu, VS::CS2, k};
            const auto ic = detail::makeTaylorGreenVortexInitialMacroState<VS>(sol);
            auto forcing = lbm::forcing::NoForcing<VS>{};
            auto bgk_srt_solver = lbm::solver::makeBgkSrtMonophaseSolver(dom, params.nu, ic, std::move(forcing));
            return detail::finishUnsteadyRun(bgk_srt_solver, params, std::forward<F>(continuation));
        }
    };


    template <
        lbm::velocity::VelocitySet VS,
        lbm::grid::Layout<VS::D> L,
        validation::RefinementsTraitsProvider Traits,
        validation::RefinementMapping<lbm::Real> NuP,
        validation::RefinementMapping<typename Traits::RefType, lbm::Iteration> MaxItP
    >
    class TaylorGreenVortex2DRefinementStep {
        public:
            explicit TaylorGreenVortex2DRefinementStep(
                setup::Physics<VS::D> physics, setup::NoRunSettings settings,
                NuP nu_policy, MaxItP max_it_policy
            ) noexcept :
                step_{std::move(physics), std::move(settings), std::move(nu_policy), std::move(max_it_policy)} {}


            [[nodiscard]] auto operator()(Traits::RefType ref) {
                return step_(
                    ref, WithTaylorGreenVortexInstance<VS, L>{},
                    [this] (const setup::LatticeInstanceParams& p, lbm::Real cell_measure) {
                        exact::TaylorGreenVortex2DExactSolution<VS::D> sol{
                            step_.physics().rho_0, p.u, p.nu, std::sqrt(VS::CS2), features::periodicDomainWaveNumber(p.n)
                        };
                        return validation::ComputeMacroStateErrors{
                            sol.wrapDensityExact(p.max_it), sol.wrapVelocityExact(p.max_it), cell_measure
                        };
                        
                    }
                );
            }


        private:
            detail::UnsteadyMonophaseRefStep<VS, Traits, NuP, MaxItP> step_;

    };


    template <
        lbm::velocity::VelocitySet VS,
        lbm::grid::Layout<VS::D> L,
        validation::RefinementsTraitsProvider Traits
    >
    struct TaylorGreenVortexRefinementStepFactory{
        template <
            validation::RefinementMapping<lbm::Real> NuP,
            validation::RefinementMapping<typename Traits::RefType, lbm::Iteration> MaxItP
        >
        [[nodiscard]] constexpr auto operator()(
            setup::Physics<VS::D> physics, setup::NoRunSettings settings,
            NuP nu_policy, MaxItP max_it_policy
        ) noexcept {
            return TaylorGreenVortex2DRefinementStep<VS, L, Traits, NuP, MaxItP>{
                std::move(physics), std::move(settings),
                std::move(nu_policy), std::move(max_it_policy)
            };
        }

    };

} // namespace sim::cases