#pragma once

#include "validation.hpp"
#include "policies/periodic.hpp"
#include "policies/bounceback.hpp"
// #include "policies/inamuro.hpp"
// #include "policies/zou_he.hpp"

namespace lbm::bcs {

    template <int D, typename... Policies>
    struct DomainBC;

    template <typename Right, typename Left>
    struct DomainBC<1, Right, Left> {};

    template <typename Right, typename Top, typename Left, typename Bottom>
    struct DomainBC<2, Left, Right, Top, Bottom> {};

    template <typename Right, typename Top, typename Left, typename Bottom, typename Front, typename Back>
    struct DomainBC<3, Left, Right, Top, Bottom, Front, Back> {};

} /* lbm::bcs */
