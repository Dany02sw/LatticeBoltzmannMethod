#pragma once

#include <cstddef>
#include <utility>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/forcing/schemes/no_forcing.hpp>
#include <lbm/solver/factories/bgk_trt_monophase_solver_factory.hpp>

#include <sim/setup/run_settings.hpp>
#include <sim/setup/physics.hpp>
#include <sim/setup/lattice_instance_params.hpp>
#include <sim/domain/axis/axis_side.hpp>
#include <sim/domain/box/lid_cavity.hpp>
#include <sim/domain/utils/hypercube_factory.hpp>
#include <sim/cases/detail/moving_wall_constant_velocity_factory.hpp>
#include <sim/cases/detail/finish_steady_state_run.hpp>
#include <sim/cases/detail/finish_unsteady_run.hpp>
#include <sim/cases/detail/rest_initial_macro_state_factory.hpp>


namespace sim::cases {

    namespace detail {
    
        template <
            lbm::velocity::VelocitySet VS, lbm::grid::Layout<VS::D> L, std::size_t WallAxis, typename F, typename FinishRun,
            typename SolverFactory = lbm::solver::BgkTrtMonophaseSolverFactory<VS, lbm::collision::MagicNumber::BestStability>
        >
        auto lidCavityCore(
            const setup::Physics<VS::D>& physics, const setup::LatticeInstanceParams& params,
            F&& continuation, FinishRun&& finish
        ) {
            constexpr domain::axis::AxisSide moving_wall_side = domain::axis::AxisSide::Plus;
            auto u_wall_fn = detail::makeMovingWallConstantVelocity<VS, WallAxis>(params.u);
            const auto sizes = domain::utils::makeHypercube<VS::D>(params.n);
            auto dom = domain::box::makeLidCavityDomain<VS, L, WallAxis, moving_wall_side>(u_wall_fn, sizes);
            const auto ic = detail::makeRestInitialMacroState<VS>(physics.rho_0);
            auto forcing = lbm::forcing::NoForcing<VS>{};
            auto solver = SolverFactory::make(dom, physics.rho_0, params.nu, ic, std::move(forcing));
            return std::forward<FinishRun>(finish)(dom, solver, params, std::forward<F>(continuation));
        }
    
    } // namespace detail


    template <
        lbm::velocity::VelocitySet VS, lbm::grid::Layout<VS::D> L, std::size_t WallAxis,
        typename SolverFactory = lbm::solver::BgkTrtMonophaseSolverFactory<VS, lbm::collision::MagicNumber::BestStability>
    >
    struct WithLidCavityInstance {
        template <typename F, typename Settings>
        auto operator()(
            const setup::Physics<VS::D>& physics, const Settings& settings,
            const setup::LatticeInstanceParams& params, F&& continuation
        ) const {
            return detail::lidCavityCore<VS, L, WallAxis>(
                physics, params, std::forward<F>(continuation),
                detail::FinishSteadyStateRun{settings}
            );
        }

        template <typename F>
        auto operator()(
            const setup::Physics<VS::D>& physics, const setup::LatticeInstanceParams& params,
            F&& continuation
        ) const {
            return detail::lidCavityCore<VS, L, WallAxis>(
                physics, params, std::forward<F>(continuation),
                detail::FinishUnsteadyRun{}
            );
        }
    };

} // namespace sim::cases