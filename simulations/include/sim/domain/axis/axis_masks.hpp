#pragma once

#include <utility>
#include <concepts>

#include <lbm/types.hpp>


namespace sim::domain::axis {

    template <typename F>
    concept AxisMaskPredicate = requires(F f, lbm::Coord size) {
        { f(size) } noexcept -> std::same_as<bool>;
    };


    template <AxisMaskPredicate FPlus, AxisMaskPredicate FMinus>
    struct AxisMasks {
        using PlusType  = FPlus;
        using MinusType = FMinus; 
        FPlus  plus;
        FMinus minus;
    };


    [[nodiscard]] inline auto makeAxisMasks(lbm::Coord size) noexcept {
        auto p = [=] (lbm::Coord raw_coord) noexcept -> bool { return raw_coord > size - 1; };
        auto m = [=] (lbm::Coord raw_coord) noexcept -> bool { return raw_coord < 0;        };
        return AxisMasks<decltype(p), decltype(m)>{std::move(p), std::move(m)};
    }

} // namespace sim::domain::axis