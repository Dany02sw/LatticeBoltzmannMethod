#pragma once

#include <concepts>
#include <span>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>

namespace lbm::collision {

    template <typename C, typename VS>
    concept CollisionalOperator =
        velocity::VelocitySet<VS> &&
        requires(
            C c,
            std::span<Real, VS::Q> f_new,
            std::span<const Real, VS::Q> f,
            const Populations<VS::Q>& f_eq
        ) {
            { c.apply(f_new, f, f_eq) } -> std::same_as<void>;
        };

} // namespace lbm::collision