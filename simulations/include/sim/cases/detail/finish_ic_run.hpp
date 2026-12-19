#pragma once

#include <utility>

#include <lbm/velocity/concepts.hpp>

#include <sim/setup/physics.hpp>
#include <sim/setup/lattice_instance_params.hpp>


namespace sim::cases::detail {

    template <lbm::velocity::VelocitySet VS, typename SolverFactory, typename Force, typename FinishRun, typename F>
    auto finishIcRun(
        auto& dom, const setup::Physics<VS::D>& physics, const setup::LatticeInstanceParams& params,
        const auto& ic, Force&& forcing, FinishRun&& finish, F&& continuation
    ) {
        auto solver = SolverFactory::make(dom, physics.rho_0, params.nu, ic, std::forward<Force>(forcing));
        return std::forward<FinishRun>(finish)(dom, solver, params, std::forward<F>(continuation));
    }

} // namespace sim::cases::detail