#pragma once

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/velocity/linalg/detail/dispatch_non_zero.hpp>

namespace lbm::velocity {

    template <VelocitySet VS, PopIndex Qq, Dim Dd>
    constexpr void accumulateComponent(Real& acc, Real rhs) noexcept {
        constexpr DirComp cq = VS::c[Qq][Dd];
        if constexpr (cq == 0) {}
        else                   acc += detail::dispatchNonZero<cq>(rhs);
    }

} // namespace lbm::velocity