#pragma once

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>


namespace lbm::velocity::detail {

    template <VelocitySet VS, PopIndex Qq, Dim Dd>
    [[nodiscard]] constexpr Real peculiarComponent(Real ud) noexcept {
        constexpr DirComp cq = VS::c[Qq][Dd];
        if constexpr (cq ==  0) return -ud;
        else                    return Real(cq) - ud;
    }

} // namespace lbm::velocity::detail