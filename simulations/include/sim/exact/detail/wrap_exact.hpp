#pragma once

#include <utility>
#include <lbm/types.hpp>

namespace sim::exact::detail {

    // template <typename Self>
    // class WrapVelocityExact {
    //     public: 
    //         explicit WrapVelocityExact(Self self) noexcept : self_{self} {}

    //         template <lbm::Dim D, typename Precompute>
    //         [[nodiscard]] auto operator()(const lbm::Coords<D>& c, const Precompute& p) const noexcept {
    //             return self_.u(c, p);
    //         }
        
    //     private:
    //         Self self_;
    // };

    // template <typename Self>
    // class WrapDensityExact {
    //     public: 
    //         explicit WrapDensityExact(Self self) noexcept : self_{self} {}

    //         template <lbm::Dim D, typename Precompute>
    //         [[nodiscard]] auto operator()(const lbm::Coords<D>& c, const Precompute& p) const noexcept {
    //             return self_.rho(c, p);
    //         }
        
    //     private:
    //         Self self_;
    // };

    template <lbm::Dim D, typename Self, typename Fn>
    [[nodiscard]] auto wrapExact(Self self, lbm::Iteration it, Fn&& fn) noexcept {
        auto p = self.precompute(it);
        return [self = std::move(self), p, fn = std::forward<Fn>(fn)] (const lbm::Coords<D>& coords) {
            return fn(self, coords, p);
        };
    }

} // namespace sim::exact::detail