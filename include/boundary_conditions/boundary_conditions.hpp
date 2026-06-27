#pragma once

#include "validation.hpp"
#include "policies/periodic.hpp"
#include "policies/bounceback.hpp"
// #include "policies/inamuro.hpp"
// #include "policies/zou_he.hpp"

namespace lbm::boundaryconditions {

    template <int D, BCHandler... Policies>
    struct DomainBC;

    template <typename Left, typename Right>
    struct DomainBC<1, Left, Right> {};

    template <typename Left, typename Right, typename Top, typename Bottom>
    struct DomainBC<2, Left, Right, Top, Bottom> {};

    template <typename Left, typename Right, typename Top, typename Bottom, typename Front, typename Back>
    struct DomainBC<3, Left, Right, Top, Bottom, Front, Back> {};

} /* lbm::boundaryconditions */         
