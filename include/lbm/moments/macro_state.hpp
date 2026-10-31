#pragma once

#include <lbm/types.hpp>

namespace lbm::moments {

    template<Dim D>
    struct MacroState {
        Real     rho;
        Real     one_over_rho;
        Field<D> u;
    };

} // namespace lbm::moments