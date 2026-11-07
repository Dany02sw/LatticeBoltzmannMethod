#pragma once

#include <chrono>
#include <lbm/types.hpp>

namespace sim::utils {

    template <typename F>
    [[nodiscard]] lbm::Real timeExecution(F&& f) {
        const auto start = std::chrono::steady_clock::now();
        f();
        const auto end = std::chrono::steady_clock::now();
        const std::chrono::duration<lbm::Real> elapsed = end - start;
        return elapsed.count();
    }


    template <typename Solver, typename ExecStrategy>
    [[nodiscard]] lbm::Real timeRun(Solver& solver, ExecStrategy&& exec) {
        return timeExecution([&](){ exec(solver); });
    }
    

} // namespace sim::utils