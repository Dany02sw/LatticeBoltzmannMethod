#pragma once

#include <chrono>

#include <tbx/io/print.hpp>

#include <lbm/types.hpp>
#include <lbm/solver/concepts.hpp>


namespace lbm::solver {

    template <typename Solver>
    [[nodiscard]] Real runTimed(Solver& solver, RunPolicy<Solver> auto&& run_policy) noexcept {
        const auto start = std::chrono::steady_clock::now();
        run_policy(solver);
        const auto end = std::chrono::steady_clock::now();
        const std::chrono::duration<Real> elapsed = end - start;
        return elapsed.count();
    }


    inline void logElapsedTime(Real elapsed_count) noexcept {
        tbx::io::print("Elapsed time: ", elapsed_count, " s\n");
    }

} // namespace lbm::solver