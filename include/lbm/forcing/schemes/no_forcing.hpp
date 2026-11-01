#pragma once

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>

namespace lbm::forcing {
    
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

        [[nodiscard]] static constexpr Real computeSourceTerm0(
            const Field<VS::D>&,
            const Field<VS::D>&
        ) noexcept {
            return {};
        }
        
    };

} // namespace lbm::forcing