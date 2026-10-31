#pragma once

#include <concepts>
#include <span>

#include <lbm/types.hpp>
#include <lbm/velocity/concepts.hpp>
#include <lbm/forcing/concepts.hpp>


namespace lbm::collision {

    template <typename C, typename VS, typename F>
    concept CollisionalOperator =
        velocity::VelocitySet<VS>   &&
        force::ForcingScheme<F, VS> &&
        requires(
            C c,
            std::span<Real, VS::Q> f_new,
            std::span<const Real, VS::Q> f,
            const Populations<VS::Q>& f_eq,
            const Field<VS::D>& u_at_idx,
            const Field<VS::D>& force_at_idx
        ) {
            { c.template apply<F>(f_new, f, f_eq, u_at_idx, force_at_idx) } -> std::same_as<void>;
        };

} // namespace lbm::collision