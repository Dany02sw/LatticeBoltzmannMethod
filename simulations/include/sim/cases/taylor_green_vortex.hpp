#pragma once

#include <utility>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/postprocess/errors/errors.hpp>
#include <lbm/forcing/schemes/no_forcing.hpp>
#include <lbm/moments/initial_macro_state.hpp>
#include <lbm/solver/factories/incompressible_srt_monophase_solver_factory.hpp>

#include <sim/setup/run_settings.hpp>
#include <sim/setup/physics.hpp>
#include <sim/setup/lattice_instance_params.hpp>
#include <sim/domain/box/taylor_green_vortex.hpp>
#include <sim/exact/taylor_green_vortex.hpp>
#include <sim/exact/utils/wrap_exact_field.hpp>
#include <sim/exact/utils/wave_components.hpp>
#include <sim/features/periodic_domain_wave_number.hpp>
#include <sim/validation/concepts.hpp>
#include <sim/validation/lattice_domain_parameters.hpp>
#include <sim/validation/errors/compute_macro_state_errors.hpp>
#include <sim/cases/detail/monophase_refinement_step.hpp>
#include <sim/cases/detail/finish_unsteady_run.hpp>


namespace sim::cases {

    namespace detail {
    
        template <lbm::velocity::VelocitySet VS>
            requires (VS::D == 2)
        [[nodiscard]] auto makeTaylorGreenVortex2DInitialMacroState(
            const exact::TaylorGreenVortex2DExactSolution<VS::D>& sol
        ) noexcept {
            return lbm::moments::makeInitialMacroState<VS>(
                exact::wrapExactField<VS::D, exact::ExactField::Density>(sol, 0),
                exact::wrapExactField<VS::D, exact::ExactField::Velocity>(sol, 0)
            );
        }


        template <lbm::velocity::VelocitySet VS>
            requires (VS::D == 3)
        [[nodiscard]] auto makeTaylorGreenVortex3DInitialMacroState(
            lbm::Real rho_0, lbm::Real u_0, lbm::Real k
        ) noexcept {
            const lbm::Real two_k = lbm::Real(2) * k;
            return lbm::moments::makeInitialMacroState<VS>(
                [=](const lbm::Coords<3>& c) noexcept -> lbm::Real {
                    constexpr lbm::Real one = lbm::Real(1);
                    constexpr lbm::Real two = lbm::Real(2);
                    return rho_0 * (
                        one + (u_0 * u_0 / (lbm::Real(16) * VS::CS2)) * (
                            exact::cosKSum<0, 1>(two_k, c)
                        ) * (
                            exact::cosKComponent<2>(two_k, c) + two
                        )
                    );
                },
                [=](const lbm::Coords<3>& c) noexcept -> lbm::Field<3> {
                    const lbm::Real u_0_cos_z_term = u_0 * std::cos(k * c[2]);
                    lbm::Field<3> u{};
                    u[0] =   exact::sinKC1cosKC2<0, 1>(k, c) * u_0_cos_z_term;
                    u[1] = - exact::sinKC1cosKC2<1, 0>(k, c) * u_0_cos_z_term;
                    return u;
                }
            );
        }
    
    } // namespace detail


    template <
        lbm::velocity::VelocitySet VS, lbm::grid::Layout<VS::D> L,
        typename SolverFactory = lbm::solver::IncompressibleSrtMonophaseSolverFactory<VS>
    >
    struct WithTaylorGreenVortexInstance {
        template <typename F>
            requires (VS::D == 2)
        auto operator()(
            const setup::Physics<VS::D>& physics, const auto&, const setup::LatticeInstanceParams& params,
            F&& continuation
        ) const {
            return (*this)(physics, params, std::forward<F>(continuation));
        }

        template <typename F>
        auto operator()(
            const setup::Physics<VS::D>& physics, const setup::LatticeInstanceParams& params,
            F&& continuation
        ) const {
            const auto sizes = domain::utils::makeHypercube<VS::D>(params.n);
            auto dom = domain::box::makeTaylorGreenVortexDomain<VS, L>(sizes);
            const lbm::Real k = features::periodicDomainWaveNumber(params.n);
            auto forcing = lbm::forcing::NoForcing<VS>{};
            const auto run = [&](auto&& ic) {
                auto inc_srt_solver = SolverFactory::make(dom, physics.rho_0, params.nu, ic, std::move(forcing));
                return detail::finishUnsteadyRun(inc_srt_solver, params, std::forward<F>(continuation));
            };
            if constexpr (VS::D == 2) {
                const exact::TaylorGreenVortex2DExactSolution<VS::D> sol{physics.rho_0, params.u, params.nu, VS::CS2, k};
                return run(detail::makeTaylorGreenVortex2DInitialMacroState<VS>(sol));
            } else if constexpr (VS::D == 3) {
                return run(detail::makeTaylorGreenVortex3DInitialMacroState<VS>(physics.rho_0, params.u, k));
            }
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
                            step_.physics().rho_0, p.u, p.nu, VS::CS2, features::periodicDomainWaveNumber(p.n)
                        };
                        return validation::ComputeMacroStateErrors{std::move(sol), p.max_it, cell_measure};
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