#pragma once

#include <concepts>
#include <lbm/types.hpp>

namespace sim::validation {

    template <typename T>
    concept RefTraits = requires {
        T::other_fixed;
    };


    template <RefTraits Traits, typename OtherFixedType>
    consteval void assertOtherFixedType() noexcept {
        static_assert(std::same_as<decltype(Traits::other_fixed), OtherFixedType>, "Uncorrect Traits::other_fixed type!");
    }


    template <RefTraits Traits, typename T>
    [[nodiscard]] constexpr auto latticeDomainParameters(T ref) noexcept {
        if constexpr (std::same_as<T, lbm::Coord>) {
            assertOtherFixedType<Traits, lbm::Real>();
            return std::pair{ref, Traits::other_fixed};
        } else {
            assertOtherFixedType<Traits, lbm::Coord>();
            return std::pair{Traits::other_fixed, ref};
        }
    } 

} // namespace sim::validation