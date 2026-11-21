#pragma once

#include <utility>
#include <filesystem>

#include <lbm/types.hpp>
#include <lbm/utils/compute_viscosity_from_reynolds.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>

#include <sim/run_monophase_forward_instance.hpp>
#include <sim/physics.hpp>
#include <sim/steady_state_run_settings.hpp>
#include <sim/lattice_instance_params.hpp>

namespace sim::app {

    template <typename T, typename VS>
    concept MonophaseInstanceObject =
        lbm::velocity::VelocitySet<VS> &&
        requires(
            T t, const Physics<VS::D>& physics, const SteadyStateRunSettings& settings,
            const LatticeInstanceParams& params
        ) {
            t(physics, settings, params, [](auto&, auto&){});
        };


    template <lbm::velocity::VelocitySet VS, MonophaseInstanceObject<VS> WithInstance>
    void forwardSteadyState(
        const Physics<VS::D>& physics, const SteadyStateRunSettings& settings,
        lbm::Coord n, lbm::Real u, lbm::Iteration max_it,
        WithInstance&& with_instance,
        const std::filesystem::path& path
    ) {
        const lbm::Real nu = lbm::utils::computeViscosityFromReynolds(u, n, physics.Re);
        const LatticeInstanceParams params { .n = n, .u = u, .nu = nu, .max_it = max_it };
        std::forward<WithInstance>(with_instance)(
            physics, settings, params,
            [&path] (auto& solver, auto& run_policy) {
                runMonophaseForwardInstance(solver, run_policy, path);
            } 
        );
    }

} // namespace sim::app