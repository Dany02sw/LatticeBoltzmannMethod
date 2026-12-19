#pragma once

#include <utility>

#include <lbm/velocity/concepts.hpp>
#include <lbm/forcing/schemes/no_forcing.hpp>

#include <sim/setup/physics.hpp>
#include <sim/setup/lattice_instance_params.hpp>
#include <sim/cases/detail/finish_ic_run.hpp>
#include <sim/cases/detail/finish_unsteady_run.hpp>


namespace sim::cases::detail {

    template <lbm::velocity::VelocitySet VS, typename SolverFactory, typename F>
    auto finishIcUnsteadyRun(
        auto& dom, const setup::Physics<VS::D>& physics, const setup::LatticeInstanceParams& params,
        const auto& ic, F&& continuation
    ) {
        return finishIcRun<VS, SolverFactory>(
            dom, physics, params, ic,
            lbm::forcing::NoForcing<VS>{}, FinishUnsteadyRun{},
            std::forward<F>(continuation)
        );
    }

} // namespace sim::cases::detail