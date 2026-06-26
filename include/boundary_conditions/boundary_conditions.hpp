#pragma once

#include "policies/periodic.hpp"
#include "policies/bounceback.hpp"
// #include "policies/inamuro.hpp"
// #include "policies/zou_he.hpp"

namespace lbm::boundaryconditions {

    template <typename... Policies>
    struct BCList{};

} /* lbm::boundaryconditions */         
