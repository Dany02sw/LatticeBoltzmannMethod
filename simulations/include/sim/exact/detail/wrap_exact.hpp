#pragma once

#include <utility>
#include <lbm/types.hpp>

namespace sim::exact::detail {

    template <lbm::Dim D, typename Self, typename Fn>
    [[nodiscard]] auto wrapExact(Self self, lbm::Iteration t, Fn&& fn) noexcept {
        auto p = self.precompute(t);
        return [self = std::move(self), p, fn = std::forward<Fn>(fn)] (const lbm::Coords<D>& coords) {
            return fn(self, coords, p);
        };
    }

} // namespace sim::exact::detail