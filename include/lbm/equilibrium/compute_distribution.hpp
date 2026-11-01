#pragma once

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <tbx/exceptions/not_implemented.hpp>

namespace lbm::equilibrium {

    template <velocity::VelocitySet VS>
    [[nodiscard]] constexpr Populations<VS::Q> computeDistribution() noexcept {
        tbx::except::NotImplemented{};
    }

} // namespace lbm::equilibrium