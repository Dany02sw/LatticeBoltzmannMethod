#pragma once

#include <cstddef>
#include <utility>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/forcing/schemes/guo_forcing.hpp>
#include <lbm/solver/factories/incompressible_trt_monophase_solver_factory.hpp>
#include <lbm/postprocess/norm/norm_kind.hpp>

#include <sim/setup/run_settings.hpp>
#include <sim/setup/physics.hpp>
#include <sim/setup/lattice_instance_params.hpp>
#include <sim/domain/channel/obstructed_duct.hpp>
#include <sim/domain/utils/hypercube_factory.hpp>
#include <sim/forcing/poiseuille.hpp>
#include <sim/features/poiseuille.hpp>
#include <sim/cases/detail/monophase_refinement_step.hpp>
#include <sim/cases/detail/finish_steady_state_run.hpp>
#include <sim/cases/detail/finish_unsteady_run.hpp>
#include <sim/cases/detail/rest_initial_macro_state_factory.hpp>
#include <sim/domain/utils/norm_ball_mask.hpp>
#include <sim/utils/min_side_center.hpp>
#include <sim/utils/resolve_axis.hpp>


namespace sim::cases {

    namespace detail {
    
        template <
            lbm::velocity::VelocitySet VS, lbm::grid::Layout<VS::D> L, std::size_t FlowAxis,
            lbm::postprocess::NormKind NK, typename F, typename FinishRun,
            typename SolverFactory =
                lbm::solver::IncompressibleTrtMonophaseSolverFactory<VS, lbm::collision::MagicNumber::BestStability>  
        >
        auto obstructedDuctCore(
            const setup::Physics<VS::D>& physics, const setup::LatticeInstanceParams& params,
            F&& continuation, lbm::Coord length_ratio, FinishRun&& finish 
        ) {
            auto sizes = domain::utils::makeHypercube<VS::D>(params.n);
            sizes[FlowAxis] *= length_ratio;
            const lbm::Coord radius = params.n / 16;
            auto center = utils::minSideCenter(sizes);
            center[FlowAxis] = sizes[FlowAxis] / 4;
            for (lbm::Dim d = 0; d < VS::D; ++d)
                if (d != FlowAxis) center[d] += radius / 4; // breaks mirror symmetry to seed vortex shedding 
            auto obst_owns = domain::utils::NormBall<VS::D, NK>{center, radius};
            auto dom = domain::channel::makeObstructedDuctDomain<VS, L, FlowAxis>(obst_owns, sizes);
            const auto ic = detail::makeRestInitialMacroState<VS>(physics.rho_0);
            const auto forcing_scheme = forcing::makePoiseuilleForcing<VS, FlowAxis, features::PoiseuilleKind::Plane>(
                lbm::forcing::GuoForcingFactory<VS>{}, params.nu, physics.rho_0, lbm::Real(params.n), params.u
            );
            auto solver = SolverFactory::make(dom, physics.rho_0, params.nu, ic, forcing_scheme);
            return std::forward<FinishRun>(finish)(dom, solver, params, std::forward<F>(continuation));
        }
    
    } // namespace detail


    template <
        lbm::velocity::VelocitySet VS, lbm::grid::Layout<VS::D> L, std::size_t FlowAxis, lbm::postprocess::NormKind NK,
        typename SolverFactory = lbm::solver::IncompressibleTrtMonophaseSolverFactory<VS, lbm::collision::MagicNumber::BestStability>
    >
    class WithObstructedDuctInstance {
        public:
            template <typename F, typename Settings>
            auto operator()(
                const setup::Physics<VS::D>& physics, const Settings& settings,
                const setup::LatticeInstanceParams& params, F&& continuation,
                lbm::Coord length_ratio = default_length_ratio_
            ) const {
                return detail::obstructedDuctCore<VS, L, FlowAxis, NK>(
                    physics, params, std::forward<F>(continuation), length_ratio,
                    detail::FinishSteadyStateRun{settings}
                );
            }

            template <typename F>
            auto operator()(
                const setup::Physics<VS::D>& physics, const setup::LatticeInstanceParams& params,
                F&& continuation, lbm::Coord length_ratio = default_length_ratio_
            ) const {
                return detail::obstructedDuctCore<VS, L, FlowAxis, NK>(
                    physics, params, std::forward<F>(continuation), length_ratio,
                    detail::FinishUnsteadyRun{}
                );
            }


        private:
            static constexpr lbm::Coord default_length_ratio_ = lbm::Coord(1);
            
    };


} // namespace sim::cases