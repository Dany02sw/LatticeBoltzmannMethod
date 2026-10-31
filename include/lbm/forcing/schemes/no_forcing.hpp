#pragma once

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>

namespace lbm::force {
    
    template <velocity::VelocitySet VS>
    struct NoForcing {
        [[nodiscard]] static constexpr Field<VS::D> evalForceAtIndex(Index) noexcept { return{}; }

        static constexpr void correctVelocity(Field<VS::D>&, Real, const Field<VS::D>&) noexcept {}

        [[nodiscard]] static constexpr Real computeSourceTerm(
            const Field<VS::D>&,
            PopIndex,
            const Field<VS::D>&
        ) noexcept {
            return {};
        }
        
    };

} // namespace lbm::force