#pragma once

#include <lbm/types.hpp>

namespace sim {

    template <lbm::Dim D>
    struct Physics {
        lbm::Real     Re    = lbm::Real(6.4);
        lbm::Real     rho_0 = lbm::Real(1);
        lbm::Field<D> u_0{};
    };

} // namespace sim