#pragma once

#include <lbm/types.hpp>

namespace lbm::utils {

    [[nodiscard]] constexpr Real computeViscosityFromReynolds(Real U, Real L, Real Re) noexcept {
        return U * L / Re;
    }

} // namespace lbm::utils