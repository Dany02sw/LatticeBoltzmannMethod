#pragma once

#include <tuple>
#include <type_traits>

namespace sim::runners {

    template <typename... TestRunners>
    auto runConvergenceTestsMain(TestRunners&&... tests) {
        return std::tuple<std::invoke_result_t<TestRunners>...>{tests()...};
    }

} // namespace sim::runners