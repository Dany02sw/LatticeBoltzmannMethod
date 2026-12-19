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
#include <sim/cases/detail/lid_cavity_domain_block.hpp>
#include <sim/cases/detail/finish_steady_state_run.hpp>
#include <sim/cases/detail/finish_unsteady_run.hpp>
#include <sim/cases/detail/finish_rest_ic_run.hpp>



namespace sim::cases {

    namespace detail {
    
        template <
            lbm::velocity::VelocitySet VS, lbm::grid::Layout<VS::D> L, std::size_t WallAxis,
            typename SolverFactory = lbm::solver::BgkTrtMonophaseSolverFactory<VS, lbm::collision::MagicNumber::BestStability>,
            domain::axis::AxisSide MovingWallSide = domain::axis::AxisSide::Plus,
            typename F, typename FinishRun
        >
        auto lidCavityCore(
            const setup::Physics<VS::D>& physics, const setup::LatticeInstanceParams& params,
            F&& continuation, FinishRun&& finish
        ) {
            auto dom = detail::lidCavityDomainBlock<VS, L, WallAxis, MovingWallSide>(params.n, params.u);
            return detail::finishRestIcRun<VS, SolverFactory>(
                dom, physics, params, lbm::forcing::NoForcing<VS>{}, std::forward<FinishRun>(finish), std::forward<F>(continuation)
            );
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
            return detail::lidCavityCore<VS, L, WallAxis, SolverFactory>(
                physics, params, std::forward<F>(continuation),
                detail::FinishSteadyStateRun{settings}
            );
        }

        template <typename F>
        auto operator()(
            const setup::Physics<VS::D>& physics, const setup::LatticeInstanceParams& params,
            F&& continuation
        ) const {
            return detail::lidCavityCore<VS, L, WallAxis, SolverFactory>(
                physics, params, std::forward<F>(continuation),
                detail::FinishUnsteadyRun{}
            );
        }
    };

} // namespace sim::cases