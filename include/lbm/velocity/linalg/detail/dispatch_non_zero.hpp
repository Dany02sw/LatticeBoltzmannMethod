#pragma once

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>


namespace lbm::velocity::detail {

    template <DirComp Cq>
        requires (Cq != 0)
    [[nodiscard]] constexpr Real dispatchNonZero(Real rhs) noexcept {
        if constexpr      (Cq ==  1) return  rhs;
        else if constexpr (Cq == -1) return -rhs;
        else                         return  rhs * Cq;
    }

} // namespace lbm::velocity::detail