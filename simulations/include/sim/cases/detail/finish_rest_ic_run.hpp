#pragma once

#include <utility>

#include <lbm/velocity/concepts.hpp>

#include <sim/setup/physics.hpp>
#include <sim/setup/lattice_instance_params.hpp>
#include <sim/cases/detail/rest_initial_macro_state_factory.hpp>
#include <sim/cases/detail/finish_ic_run.hpp>


namespace sim::cases::detail {

    template <lbm::velocity::VelocitySet VS, typename SolverFactory, typename Force, typename FinishRun, typename F>
    auto finishRestIcRun(
        auto& dom, const setup::Physics<VS::D>& physics, const setup::LatticeInstanceParams& params,
        Force&& forcing, FinishRun&& finish, F&& continuation
    ) {
        const auto ic = makeRestInitialMacroState<VS>(physics.rho_0);
        return finishIcRun<VS, SolverFactory>(
            dom, physics, params, ic,
            std::forward<Force>(forcing), std::forward<FinishRun>(finish), std::forward<F>(continuation)
        );
    }

} // namespace sim::cases::detail