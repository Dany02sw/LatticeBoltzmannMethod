#pragma once

#include "validation.hpp"
#include "policies/periodic.hpp"
#include "policies/bounceback.hpp"
// #include "policies/inamuro.hpp"
// #include "policies/zou_he.hpp"

namespace lbm::bcs {

    template <int D, typename... Policies>
    struct DomainBC{
        using policies_tuple = std::tuple<Policies...>;
        policies_tuple policies;
    };

    template <typename Right, typename Left>
    struct DomainBC<1, Right, Left> {
        using policies_tuple = std::tuple<Right, Left>;
        policies_tuple policies;
    };

    template <typename Right, typename Top, typename Left, typename Bottom>
    struct DomainBC<2, Right, Top, Left, Bottom> {
        using policies_tuple = std::tuple<Right, Top, Left, Bottom>;
        policies_tuple policies;
    };

    template <typename Right, typename Top, typename Left, typename Bottom, typename Front, typename Back>
    struct DomainBC<3, Right, Top, Left, Bottom, Front, Back> {
        using policies_tuple = std::tuple<Right, Top, Left, Bottom, Front, Back>;
        policies_tuple policies;
    };

} /* lbm::bcs */
