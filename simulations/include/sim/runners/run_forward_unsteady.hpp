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
#include <lbm/solver/run_timed.hpp>

#include <sim/setup/physics.hpp>
#include <sim/setup/lattice_instance_params.hpp>
#include <sim/cases/concepts.hpp>
#include <sim/runners/run_monophase_instance.hpp>
#include <sim/io/results_path.hpp>


namespace sim::runners {

    namespace detail {

        template <typename Solver, typename PvdWriter, typename MacroState>
        class AdvanceAccumulateWrite {
            public:
                explicit AdvanceAccumulateWrite(Solver& solver, PvdWriter& pvd_writer, const MacroState& macro) noexcept :
                    solver_{solver}, pvd_writer_{pvd_writer}, macro_{macro} {}

                void operator()(auto&& advance_policy, lbm::Iteration time) noexcept {
                    const lbm::solver::TimedRun timed = lbm::solver::runTimed(solver_, std::forward<decltype(advance_policy)>(advance_policy));
                    total_ += timed;
                    pvd_writer_.writeFrame(time, macro_);
                }

                [[nodiscard]] const lbm::solver::TimedRun& total() const noexcept { return total_; }

            private:
                Solver& solver_;
                PvdWriter& pvd_writer_;
                const MacroState& macro_;
                lbm::solver::TimedRun total_{ .elapsed = lbm::Real(0), .n_steps = lbm::Iteration(0) };
                
        };
    
    } // namespace detail


    template <
        lbm::velocity::VelocitySet VS, lbm::grid::Layout<VS::D> L,
        cases::MonophaseInstanceObject<VS> WithInstance
    >
    void runForwardUnsteady(
        const setup::Physics<VS::D>& physics, lbm::Iteration save_every,
        const setup::LatticeRunParams& run_params,
        WithInstance&& with_instance,
        std::string_view case_tag
    ) {
        std::string run_tag = io::resultsTag<VS::D>(case_tag, run_params.n, physics.Re);
        std::filesystem::path dir = io::pvdResultsDir(case_tag, std::move(run_tag));
        const lbm::Real nu = lbm::utils::computeViscosityFromReynolds(run_params.u, run_params.n, physics.Re);
        const setup::LatticeInstanceParams params{run_params, nu};
        std::forward<WithInstance>(with_instance)(
            physics, save_every, params,
            [&, dir = std::move(dir)] (auto& solver, auto&) {
                lbm::postprocess::MacroStatePvdWriter<VS::D, L> pvd_writer{
                    dir, case_tag, solver.domain().layout()
                };
                const auto run_policy = lbm::solver::makeChunkAdvancePolicy(params.max_it, save_every);
                detail::AdvanceAccumulateWrite adv_acc_write{solver, pvd_writer, solver.domain().macroState()};
                for(lbm::Iteration chunk = 1; chunk <= run_policy.nChunks(); ++chunk) {
                    adv_acc_write(
                        [&] (auto& s) noexcept -> lbm::Iteration { return run_policy.advanceChunk(s); },
                        chunk * save_every
                    );
                }
                if (run_policy.remainder() > 0) {
                    adv_acc_write(
                        [&] (auto& s) noexcept -> lbm::Iteration { return run_policy.advanceRemainder(s); },
                        params.max_it
                    );
                }
                lbm::solver::logElapsedTime(adv_acc_write.total(), solver.domain().nFluidNodes());
            } 
        );
    }

} // namespace sim::runners