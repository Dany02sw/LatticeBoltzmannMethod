#pragma once

#include <utility>
#include <filesystem>
#include <string_view>

#include <lbm/types.hpp>
#include <lbm/utils/compute_viscosity_from_reynolds.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/grid/concepts.hpp>
#include <lbm/postprocess/io/macro_state_pvd_writer.hpp>
#include <lbm/solver/run_policies_factories.hpp>

#include <sim/setup/run_settings.hpp>
#include <sim/setup/physics.hpp>
#include <sim/setup/lattice_instance_params.hpp>
#include <sim/cases/concepts.hpp>
#include <sim/runners/run_monophase_instance.hpp>
#include <sim/io/results_path.hpp>


namespace sim::runners {

    template <
        lbm::velocity::VelocitySet VS, lbm::grid::Layout<VS::D> L,
        cases::MonophaseInstanceObject<VS> WithInstance
    >
    void runForwardUnsteady(
        const setup::Physics<VS::D>& physics, const setup::UnsteadyRunSettings& settings,
        const setup::LatticeRunParams& run_params,
        WithInstance&& with_instance,
        std::string_view case_tag
    ) {
        std::filesystem::path dir = io::resultsDir(case_tag);
        const lbm::Real nu = lbm::utils::computeViscosityFromReynolds(run_params.u, run_params.n, physics.Re);
        const setup::LatticeInstanceParams params{run_params, nu};
        std::forward<WithInstance>(with_instance)(
            physics, settings, params,
            [&, dir = std::move(dir)] (auto& solver, auto&) {
                lbm::postprocess::MacroStatePvdWriter<VS::D, L> pvd_writer{
                    dir, case_tag, solver.domain().layout()
                };
                const auto run_policy = lbm::solver::makeChunkAdvancePolicy(params.max_it, settings.save_every);
                const auto& macro_state = solver.domain().macroState();
                for(lbm::Iteration chunk = 1; chunk <= run_policy.nChunks(); ++chunk) {
                    run_policy.advanceChunk(solver);
                    pvd_writer.writeFrame(chunk * settings.save_every, macro_state);
                }
                if (run_policy.reminder() > 0) {
                    run_policy.advanceRemainder(solver);
                    pvd_writer.writeFrame(params.max_it, macro_state);
                }
            } 
        );
    }

} // namespace sim::runners