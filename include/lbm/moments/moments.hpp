#pragma once

#include <lbm/types.hpp>

namespace lbm::moments {

    template<Dim D>
    struct Moments {
        Real     rho;
        Field<D> j;
    };

} // namespace lbm::moments