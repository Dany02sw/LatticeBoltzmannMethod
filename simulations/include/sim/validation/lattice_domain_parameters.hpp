#pragma once

#include <concepts>
#include <type_traits>
#include <lbm/types.hpp>

#include <sim/validation/concepts.hpp>

namespace sim::validation {

    namespace detail {

        template <RefinementsTraitsProvider Traits, typename OtherFixedType>
        consteval void assertOtherFixedType() noexcept {
            static_assert(std::same_as<std::remove_cv_t<decltype(Traits::other_fixed)>, OtherFixedType>, "Uncorrect Traits::other_fixed type!");
        }
    
    } // namespace detail


    template <RefinementsTraitsProvider Traits, typename T>
    [[nodiscard]] constexpr auto latticeDomainParameters(T ref) noexcept {
        if constexpr (std::same_as<T, lbm::Coord>) {
            detail::assertOtherFixedType<Traits, lbm::Real>();
            return std::pair{ref, Traits::other_fixed};
        } else {
            detail::assertOtherFixedType<Traits, lbm::Coord>();
            return std::pair{Traits::other_fixed, ref};
        }
    } 

} // namespace sim::validation