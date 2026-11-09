#pragma once

#include <array>
#include <utility>
#include <cstddef>

#include <lbm/types.hpp>
#include <sim/domain/axis_masks.hpp>


namespace sim::domain {

    template <lbm::Dim D, AxisMaskPredicate FPlus, AxisMaskPredicate FMinus>
    class BoxMasks {
        public:
            explicit BoxMasks(const lbm::Coords<D>& sizes) noexcept :
                masks_{makeMasks(sizes, std::make_index_sequence<D>{})} {}

            [[nodiscard]] auto plus(lbm::DimIndex axis) const noexcept {
                return getAxis(axis, &AxisMasks<FPlus, FMinus>::plus);
            }

            [[nodiscard]] auto minus(lbm::DimIndex axis) const noexcept {
                return getAxis(axis, &AxisMasks<FPlus, FMinus>::minus);
            }


        private:
            const std::array<AxisMasks<FPlus, FMinus>, D> masks_;

            template <typename Member>
            [[nodiscard]] auto getAxis(lbm::DimIndex axis, Member AxisMasks<FPlus, FMinus>::* field) const noexcept {
                auto selected = masks_[axis].*field;
                return [selected, axis] (const lbm::Coords<D>& raw_target) noexcept -> bool {
                    return selected(raw_target[axis]);
                };
            }

            template <std::size_t... Is>
            [[nodiscard]] static std::array<AxisMasks<FPlus, FMinus>, D> makeMasks(
                const lbm::Coords<D>& sizes, std::index_sequence<Is...>
            ) noexcept {
                return { makeAxisMasks(sizes[Is])... };
            }

    };


    template <lbm::Dim D>
    [[nodiscard]] auto makeBoxMasks(const lbm::Coords<D>& sizes) noexcept {
        using AM = decltype(makeAxisMasks(lbm::Coord{}));
        return BoxMasks<D, AM::PlusType, AM::MinusType>{sizes};
    }

} // namespace sim::domain