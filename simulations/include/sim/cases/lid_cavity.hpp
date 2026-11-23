#pragma once

#include <cstddef>
#include <utility>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/forcing/schemes/no_forcing.hpp>
#include <lbm/moments/initial_macro_state.hpp>
#include <lbm/solver/factories/bgk_trt_monophase_solver_factory.hpp>

#include <sim/steady_state_run_settings.hpp>
#include <sim/physics.hpp>
#include <sim/lattice_instance_params.hpp>
#include <sim/domain/axis/axis_side.hpp>
#include <sim/domain/box/lid_cavity.hpp>
#include <sim/domain/utils/hypercube_factory.hpp>
#include <sim/cases/detail/moving_wall_constant_velocity_factory.hpp>
#include <sim/cases/detail/finish_steady_state_run.hpp>


namespace sim::cases {

    template <lbm::velocity::VelocitySet VS, lbm::grid::Layout<VS::D> L, std::size_t WallAxisIdx>
    struct WithLidCavityInstance {
        template <typename F>
        auto operator()(
            const Physics<VS::D>& physics, const SteadyStateRunSettings& settings,
            const LatticeInstanceParams& params, F&& continuation
        ) const {
            constexpr domain::axis::AxisSide moving_wall_side = domain::axis::AxisSide::Plus;
            auto u_wall_fn = detail::makeMovingWallConstantVelocity<VS, WallAxisIdx>(params.u);
            const auto sizes = domain::utils::makeHypercube<VS::D>(params.n);
            auto dom = domain::box::makeLidCavityDomain<VS, L, WallAxisIdx, moving_wall_side>(u_wall_fn, sizes);
            const auto ic = lbm::moments::makeConstantInitialMacroState<VS>(physics.rho_0, physics.u_0);
            auto forcing = lbm::forcing::NoForcing<VS>{};
            auto bgk_trt_solver = lbm::solver::makeBgkTrtMonophaseSolver<lbm::collision::MagicNumber::BestStability>(dom, params.nu, ic, std::move(forcing));
            return detail::finishSteadyStateRun(dom, bgk_trt_solver, params, settings, std::forward<F>(continuation));
        }
    };

} // namespace sim::cases