#pragma once

#include <alias.hpp>

namespace lbm::moments {

    template<Dim D>
    struct MacroState{
        Real     rho;
        Field<D> u;
    };

} // namespace lbm::moments