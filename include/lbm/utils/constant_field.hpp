#pragma once

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>

namespace lbm::utils {

    template <velocity::VelocitySet VS, typename T>
    [[nodiscard]] auto constantField(T constant) noexcept {
        return [constant] (const Coords<VS::D>&) { return constant; };
    }

} // namespace lbm::utils