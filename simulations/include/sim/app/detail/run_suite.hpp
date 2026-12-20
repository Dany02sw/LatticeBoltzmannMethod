#pragma once

#include <cstddef>

namespace sim::app::detail {

    template <typename Enum, typename F>
        requires requires { Enum::Count; }
    void runSuite(F&& f) {
        for (std::size_t c = 0; c < std::size_t(Enum::Count); ++c)
            f(static_cast<Enum>(c));
    }

} // namespace sim::app::detail