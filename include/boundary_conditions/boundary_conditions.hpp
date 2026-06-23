#pragma once

#include "bc_handlers/periodic.hpp"
#include "bc_handlers/bounceback.hpp"
#include "bc_handlers/inamuro.hpp"
#include "bc_handlers/zou_he.hpp"

#include "../../velocity_sets/velocity_sets.hpp"

namespace lbm::boundaryconditions {

    enum class Type{
        Periodic,
        Bounceback,
        Inamuro,
        ZouHe
    };


    template <Type T, lbm::velocity::Type VT> struct Traits;
    template <lbm::velocity::Type VT> struct Traits<Type::Periodic,   VT> { using type = PeriodicHandler; };
    template <lbm::velocity::Type VT> struct Traits<Type::Bounceback, VT> { using type = BouncebackHandler; };
    template <lbm::velocity::Type VT> struct Traits<Type::Inamuro,    VT> { using type = InamuroHandler; };
    template <lbm::velocity::Type VT> struct Traits<Type::ZouHe,      VT> { using type = ZouHeHandler; };

} /* lbm::boundaryconditions */         
