#pragma once

#include <array>
#include <utility>
#include <cstddef>

#include <lbm/types.hpp>
#include <sim/domain/axis/axis_masks.hpp>


namespace sim::domain::axis {

    enum class CornerMode { Close, Open };

    template <lbm::Dim D, axis::AxisMaskPredicate FPlus, axis::AxisMaskPredicate FMinus>
    class AllAxesMasks {
        public:
            explicit AllAxesMasks(const lbm::Coords<D>& sizes) noexcept :
                masks_{makeMasks(sizes, std::make_index_sequence<D>{})} {}

            template <CornerMode Mode = CornerMode::Close>
            [[nodiscard]] auto plus(lbm::DimIndex axis) const noexcept {
                return openOrClose<Mode>(axis, &axis::AxisMasks<FPlus, FMinus>::plus);
            }

            template <CornerMode Mode = CornerMode::Close>
            [[nodiscard]] auto minus(lbm::DimIndex axis) const noexcept {
                return openOrClose<Mode>(axis, &axis::AxisMasks<FPlus, FMinus>::minus);
            }


        private:
            std::array<axis::AxisMasks<FPlus, FMinus>, D> masks_;

            template <CornerMode Mode, typename Member>
            [[nodiscard]] auto openOrClose(lbm::DimIndex axis, Member axis::AxisMasks<FPlus, FMinus>::* field) const noexcept {
                if constexpr (Mode == CornerMode::Close) return closeSide(axis, field);
                else                                     return openSide(axis, field);
            }

            template <typename Member>
            [[nodiscard]] auto closeSide(lbm::DimIndex axis, Member axis::AxisMasks<FPlus, FMinus>::* field) const noexcept {
                auto selected = masks_[axis].*field;
                return [selected, axis] (const lbm::Coords<D>& raw_target) noexcept -> bool {
                    return selected(raw_target[axis]);
                };
            }

            template <typename Member>
            [[nodiscard]] auto openSide(lbm::DimIndex axis, Member axis::AxisMasks<FPlus, FMinus>::* field) const noexcept {
                return [masks = masks_, axis, field] (const lbm::Coords<D>& raw_target) noexcept -> bool {
                    if (!(masks[axis].*field)(raw_target[axis])) return false;
                    for (lbm::DimIndex d = 0; d < lbm::DimIndex(D); ++d) {
                        if (d == axis) continue;
                        if (masks[d].plus(raw_target[d]) || masks[d].minus(raw_target[d])) return false;
                    }
                    return true;
                };
            }

            template <std::size_t... Is>
            [[nodiscard]] static std::array<axis::AxisMasks<FPlus, FMinus>, D> makeMasks(
                const lbm::Coords<D>& sizes, std::index_sequence<Is...>
            ) noexcept {
                return { makeAxisMasks(sizes[Is])... };
            }

    };


    template <lbm::Dim D>
    [[nodiscard]] constexpr auto makeAllAxesMasks(const lbm::Coords<D>& sizes) noexcept {
        using AM = decltype(axis::makeAxisMasks(lbm::Coord{}));
        return AllAxesMasks<D, AM::PlusType, AM::MinusType>{sizes};
    }

} // namespace sim::domain::axis::axis