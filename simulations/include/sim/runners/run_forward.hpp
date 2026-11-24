#pragma once

#include <utility>
#include <filesystem>

#include <lbm/types.hpp>
#include <lbm/utils/compute_viscosity_from_reynolds.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>

#include <sim/setup/run_settings.hpp>
#include <sim/setup/physics.hpp>
#include <sim/setup/lattice_instance_params.hpp>
#include <sim/cases/concepts.hpp>
#include <sim/runners/run_monophase_forward_instance.hpp>


namespace sim::runners {

    template <lbm::velocity::VelocitySet VS, cases::MonophaseInstanceObject<VS> WithInstance>
    void forwardSteadyState(
        const setup::Physics<VS::D>& physics, const setup::SteadyStateRunSettings& settings,
        const setup::LatticeRunParams& run_params,
        WithInstance&& with_instance,
        const std::filesystem::path& path
    ) {
        const lbm::Real nu = lbm::utils::computeViscosityFromReynolds(run_params.u, run_params.n, physics.Re);
        const setup::LatticeInstanceParams params{run_params, nu};
        std::forward<WithInstance>(with_instance)(
            physics, settings, params,
            [&path] (auto& solver, auto& run_policy) {
                runMonophaseForwardInstance(solver, run_policy, path);
            } 
        );
    }

} // namespace sim::runners