#pragma once

#include <chrono>

#include <tbx/io/print.hpp>

#include <lbm/types.hpp>
#include <lbm/solver/concepts.hpp>


namespace lbm::solver {

    struct TimedRun {
        Real      elapsed;
        Iteration n_steps;

        constexpr TimedRun& operator+=(const TimedRun& other) noexcept {
            elapsed += other.elapsed;
            n_steps += other.n_steps;
            return *this;
        } 
    };


    template <typename Solver>
    [[nodiscard]] TimedRun runTimed(Solver& solver, RunPolicy<Solver> auto&& run_policy) noexcept {
        const auto start  = std::chrono::steady_clock::now();
        const Iteration n = run_policy(solver);
        const auto end    = std::chrono::steady_clock::now();
        const std::chrono::duration<Real> elapsed = end - start;
        return { .elapsed = elapsed.count(), .n_steps = n };
    }


    inline void logElapsedTime(Real elapsed, Iteration n_steps, BufferSize n_fluid_nodes) noexcept {
        const Real mlups = Real(n_steps) * Real(n_fluid_nodes) / elapsed * Real(1e-6);
        tbx::io::print("Elapsed time: ", elapsed, " s — ", n_steps, " it — ", mlups, " MLUPS\n");
    }

    inline void logElapsedTime(TimedRun timed_run, BufferSize n_fluid_nodes) noexcept {
        logElapsedTime(timed_run.elapsed, timed_run.n_steps, n_fluid_nodes);
    }

} // namespace lbm::solver