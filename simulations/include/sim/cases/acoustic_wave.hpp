#pragma once

#include <cstddef>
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
#include <sim/domain/axis/acoustic_wave.hpp>
#include <sim/exact/acoustic_wave.hpp>
#include <sim/features/acoustic_wave.hpp>
#include <sim/validation/concepts.hpp>
#include <sim/validation/lattice_domain_parameters.hpp>
#include <sim/validation/errors/field_validation.hpp>
#include <sim/validation/errors/compute_validation_errors.hpp>
#include <sim/cases/detail/resolve_instance_params.hpp>
#include <sim/cases/detail/monophase_refinement_step.hpp>
#include <sim/cases/detail/finish_unsteady_run.hpp>
#include <sim/io/field_names.hpp>


namespace sim::cases {

    namespace detail {
    
        template <lbm::velocity::VelocitySet VS, std::size_t WaveAxis>
        [[nodiscard]] auto makeAcousticWaveInitialMacroState(
            lbm::Real rho_0, const features::AcousticWaveParams& wp
        ) noexcept {
            return lbm::moments::makeConstantVelocityInitialMacroState<VS>(
                [=] (const lbm::Coords<VS::D>& coords) {
                    return rho_0 + wp.delta_rho * std::sin(wp.k * coords[WaveAxis]);
                },
                lbm::Field<VS::D>{}
            );
        }
    
    } // namespace detail


    template <lbm::velocity::VelocitySet VS, lbm::grid::Layout<VS::D> L, std::size_t WaveAxis>
    class WithAcousticWaveInstance {
        public:
            explicit WithAcousticWaveInstance(const features::AcousticWaveParams& wp) noexcept : wp_{wp} {}
            template <typename F>
            auto operator()(
                const setup::Physics<VS::D>& physics, const auto&, const setup::LatticeInstanceParams& params,
                F&& continuation
            ) const {
                const auto sizes = domain::utils::makeHypercube<VS::D>(params.n);
                auto dom = domain::axis::makeAcousticWaveDomain<VS, L>(sizes);
                const auto ic = detail::makeAcousticWaveInitialMacroState<VS, WaveAxis>(physics.rho_0, wp_);
                auto forcing = lbm::forcing::NoForcing<VS>{};
                auto bgk_srt_solver = lbm::solver::makeBgkSrtMonophaseSolver(dom, params.nu, ic, std::move(forcing));
                return detail::finishUnsteadyRun(bgk_srt_solver, params, std::forward<F>(continuation));
            }

        private:
            const features::AcousticWaveParams& wp_;
    };


    template <
        lbm::velocity::VelocitySet VS,
        lbm::grid::Layout<VS::D> L,
        std::size_t WaveAxis,
        validation::RefinementsTraitsProvider Traits,
        validation::RefinementMapping<lbm::Real> NuP,
        validation::RefinementMapping<typename Traits::RefType, lbm::Iteration> MaxItP
    >
    class AcousticWaveRefinementStep {
        public:
            explicit AcousticWaveRefinementStep(
                setup::Physics<VS::D> physics, setup::UnsteadyRunSettings settings, features::AcousticWaveParams wp,
                NuP nu_policy, MaxItP max_it_policy
            ) noexcept :
                step_{std::move(physics), std::move(settings), std::move(nu_policy), std::move(max_it_policy)}, wp_{std::move(wp)} {}


            [[nodiscard]] auto operator()(Traits::RefType ref) {
                return step_(
                    ref, WithAcousticWaveInstance<VS, L, WaveAxis>{wp_},
                    [this] (const setup::LatticeInstanceParams& p, lbm::Real cell_measure) {
                        exact::AcousticWaveExactSolution<VS::D, WaveAxis> sol{
                            p.nu, std::sqrt(VS::CS2), step_.physics().rho_0, wp_
                        };
                        return [sol, cell_measure, p] (const auto& domain) {
                            return validation::computeValidationErrors<VS::D>(
                                domain.layout(), cell_measure,
                                validation::FieldValidation{
                                    domain.macroState().velocityField(), sol.wrapVelocityExact(p.max_it), io::velocity_field_name
                                },
                                validation::FieldValidation{
                                    domain.macroState().densityField(), sol.wrapDensityExact(p.max_it), io::density_field_name
                                }  
                            );
                        };
                    }
                );
            }


        private:
            detail::UnsteadyMonophaseRefStep<VS, Traits, NuP, MaxItP> step_;
            features::AcousticWaveParams wp_;

    };


    template <
        lbm::velocity::VelocitySet VS,
        lbm::grid::Layout<VS::D> L,
        std::size_t WaveAxis,
        validation::RefinementsTraitsProvider Traits,
        validation::RefinementMapping<lbm::Real> NuP,
        validation::RefinementMapping<typename Traits::RefType, lbm::Iteration> MaxItP
    >
    [[nodiscard]] constexpr auto makeAcousticWaveRefinementStep(
        setup::Physics<VS::D> physics, setup::UnsteadyRunSettings settings, features::AcousticWaveParams wp,
        NuP nu_policy, MaxItP max_it_policy
    ) noexcept {
        return AcousticWaveRefinementStep<VS, L, WaveAxis, Traits, NuP, MaxItP>{
            std::move(physics), std::move(settings), std::move(wp),
            std::move(nu_policy), std::move(max_it_policy)
        };
    }


    template <
        lbm::velocity::VelocitySet VS,
        lbm::grid::Layout<VS::D> L,
        std::size_t WaveAxis,
        validation::RefinementsTraitsProvider Traits
    >
    class AcousticWaveRefinementStepFactory{
        public:
            explicit AcousticWaveRefinementStepFactory(features::AcousticWaveParams wp) noexcept : wp_{std::move(wp)} {}
            
            template <
                validation::RefinementMapping<lbm::Real> NuP,
                validation::RefinementMapping<typename Traits::RefType, lbm::Iteration> MaxItP
            >
            [[nodiscard]] constexpr auto operator()(
                setup::Physics<VS::D> physics, setup::UnsteadyRunSettings settings,
                NuP nu_policy, MaxItP max_it_policy
            ) noexcept {
                return makeAcousticWaveRefinementStep<VS, L, WaveAxis, Traits>(
                    std::move(physics), std::move(settings), wp_,
                    std::move(nu_policy), std::move(max_it_policy)
                );
            }

        private:
            features::AcousticWaveParams wp_;
    };

} // namespace sim::cases