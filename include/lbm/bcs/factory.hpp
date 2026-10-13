#pragma once

#include <type_traits>
#include <utility>

#include <lbm/types.hpp>
#include <lbm/bcs/detail/domain_bcs.hpp>

namespace lbm::bcs {

    namespace detail {
        
        template <Dim D>
        [[nodiscard]] constexpr bool checkValidDimension(){
            return ((D >= 1) && (D <= 3));
        }

        template <typename... Args>
        [[nodiscard]] constexpr std::size_t countVariadicTypes(){
            return sizeof...(Args);
        }

        template <Dim D, typename... Args>
        [[nodiscard]] constexpr bool checkCoherence(){
            return checkValidDimension<D>() && (countVariadicTypes<Args...>() == 2*D);
        }

    } // namespace detail


    template <Dim D, typename... Policies>
    [[nodiscard]] auto makeDomainBCs(Policies&&... policies){
        static_assert(
            detail::checkCoherence<D, Policies...>(),
            "ERROR: the number of boundary condition policies must be equal to 2*Dimension!"
        );

        using BC = DomainBC<D, std::decay_t<Policies>...>;

        return BC{ typename BC::policies_tuple(std::forward<Policies>(policies)...) };
    }


    template <Dim D, typename... Policies>
    [[nodiscard]] auto makeDomainBCs(){
        return makeDomainBCs<D>(Policies{}...);
    }

} // namespace lbm::bcs